#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// ==========================================
// 1. Opaque Kernel Handles & Semantic Types
// ==========================================
typedef uint64_t PID;
typedef uint64_t TID;
typedef uint64_t SID;
typedef uint64_t SGID;
typedef uint64_t SSID;
typedef uint64_t DID;
typedef int64_t  TPID;
typedef uint64_t BARtoken;
typedef uint64_t Channel;
typedef uint64_t VirtualAddress;
typedef uint64_t VirtualPage;
typedef uint64_t bitmask64;
typedef uint16_t bitmask16;
typedef uint32_t InterruptID;

// ==========================================
// 2. Segment Allocation Bitmask Flags
// ==========================================
#define SEG_FLAG_RW             (1U << 0)  // 0 = R/O, 1 = R/W (via SetSegmentFlags)
#define SEG_FLAG_COW            (1U << 1)  // Copy-on-Write
#define SEG_FLAG_COMMIT_NOW     (1U << 2)  // Commit physical frames immediately
#define SEG_FLAG_WRITE_THROUGH  (1U << 3)  // 0 = Write-Back, 1 = Write-Through
#define SEG_FLAG_DPC_WC         (1U << 4)  // Disable Page Cache -> Write-Combining
#define SEG_FLAG_EXE            (1U << 5)  // Executable
#define LARGE_PAGE_SEG          (1U << 6)  // Large hardware page tier
#define HUGE_PAGE_SEG           (1U << 7)  // Huge hardware page tier
#define SEG_FLAG_GUARD_BOT      (1U << 8)  // Lower-bound guard page
#define SEG_FLAG_GUARD_TOP      (1U << 9)  // Upper-bound guard page
#define SEG_FLAG_SIG_ISO        (1U << 10) // Disable ShareSegment
#define SEG_FLAG_PIN            (1U << 11) // Pin physical page frames

// ==========================================
// 3. Process Execution Modes & Creation Blueprint
// ==========================================
#define CPU_MODE_USER        (1ULL << 0) // Standard unprivileged user process
#define CPU_MODE_DRIVER      (1ULL << 1) // User-space hardware driver (BAR/IRQ capable)
#define CPU_MODE_KERNEL_KIT  (1ULL << 2) // Privileged system service

typedef struct SegmentMapEntry {
    VirtualAddress virtual_addr; // Key: VA
    SSID           ssid;         // Value: SSID handle
} SegmentMapEntry;

typedef struct SegmentMap {
    uint64_t         total;
    SegmentMapEntry *entries;
} SegmentMap;

typedef struct ArgList {
    uint64_t     total;
    const char **args;
} ArgList;

typedef struct ACLEntry {
    int16_t topic_index;
    int16_t _pad[3];
    int64_t bitmask;
} ACLEntry;

typedef struct ACLMap {
    uint64_t  total;
    ACLEntry *entries;
} ACLMap;

typedef struct ProcessControlForm {
    SegmentMap     segments;
    VirtualAddress entry_point_offset;
    SSID           stack;
    uint64_t       cpu_mode;
    ArgList        arguments;
    ACLMap         initial_P_ACL;
    uint16_t       priority;
    uint16_t       maxThreads;
    uint32_t       maxCoreTime; // e.g., microseconds per slice
} ProcessControlForm;




// ==========================================
// 4.EnvirementalLibary and processContext
// ==========================================
typedef struct InitialSegmentInfo {
    SSID        ssid;
    VirtualPage base_vpn;
    uint64_t    page_count;
    uint16_t    flags;
    uint16_t    reserved[3];
} InitialSegmentInfo;

typedef struct ProcessContext {
    // ABI & Process Identity
    uint32_t    abi_version;
    uint32_t    cpu_core_count;
    PID         pid;
    SID         sid;
    TID         main_tid;

    // Hardware & Auto-Derived HostRAM Quotas
    uint64_t    base_page_size;       // e.g., 4096 (x64) or 16384 (ARM64)
    uint64_t    host_ram_pages;       // Total physical pages installed on host
    uint64_t    max_allowed_pages;    // Kernel-derived page budget from HostRAM
    uint32_t    max_allowed_segments; // Kernel-derived segment count ceiling
    uint32_t    reserved;

    // Main Thread Initial Stack Info
    SGID        stack_sgid;
    VirtualPage stack_base_vpn;
    uint64_t    stack_page_count;

    // Bootstrap Mappings & IPC Channels (placed directly below struct on stack)
    uint64_t                  initial_ssid_count;
    const InitialSegmentInfo *initial_ssids;
    uint64_t                  initial_channel_count;
    const Channel            *initial_channels;
} ProcessContext;


// ==========================================
// 5. Capability Check & Hardware Device Tables
// ==========================================
typedef struct Topic_Request {
    TPID    tpid;
    int8_t  check_bit;
    uint8_t _pad[7];
} Topic_Request;

typedef struct CheckForm {
    Topic_Request request[128];
    int32_t       count;
    uint32_t      _pad;
} CheckForm;

typedef struct BarRequest {
    uint8_t     bar_index;       // Which BAR (0-5)
    uint8_t     _pad[7];
    VirtualPage virtual_Page;
} BarRequest;

typedef struct BarMappingRequestTable {
    uint8_t    request_count;
    uint8_t    _pad[7];
    BarRequest requests[];
} BarMappingRequestTable;

typedef struct DeviceBarInfo {
    uint64_t size;
    bool     is_mmio;
    uint8_t  _pad[7];
} DeviceBarInfo;

typedef struct DeviceInfo {
    DID           did;
    InterruptID   irq;
    uint16_t      vendor_id;
    uint16_t      device_id;
    uint8_t       bus;
    uint8_t       slot;
    uint8_t       func;
    uint8_t       _pad;
    DeviceBarInfo bars[6];
} DeviceInfo;

// ==========================================
// 6. IPC Message Envelopes & Session Routing
// ==========================================
#define IPC_OK          0
#define IPC_ERR_FULL   -1
#define IPC_ERR_CLOSED -2
#define IPC_ERR_PERM   -3

typedef struct header {
    uint32_t sender_pid;
    uint32_t payloadSize;
} header;

typedef struct envelope {
    header  info;
    uint8_t payload[];
} envelope;

typedef struct ChannelTranslationEntry {
    Channel virtual_channel;
    Channel target_channel;
    PID     target_pid;
} ChannelTranslationEntry;

typedef struct ChannelTranslationTable {
    uint32_t                entry_count;
    uint32_t                _pad;
    ChannelTranslationEntry entries[];
} ChannelTranslationTable;

// ==========================================
// 7. Syscall Dispatch Numbers
// (Register conventions defined in arch-specific headers)
// ==========================================
typedef enum SyscallID {
    SYS_CREATE_SEGMENT = 0,
    SYS_SET_SEGMENT_FLAGS,
    SYS_FREE_SEGMENT,
    SYS_SHARE_SEGMENT,
    SYS_ACCEPT_SEGMENT,
    SYS_SWAP_SEGMENTS,

    SYS_CREATE_PROCESS,
    SYS_TERMINATE_PROCESS,
    SYS_SUSPEND_PROCESS,
    SYS_RESUME_PROCESS,
    SYS_EXIT,
    SYS_CHECK_PERMISSION,

    SYS_CREATE_THREAD,
    SYS_TERMINATE_THREAD,
    SYS_SUSPEND_THREAD,
    SYS_RESUME_THREAD,
    SYS_YIELD,

    SYS_OPEN_CHANNEL,
    SYS_SEND_ARGU,
    SYS_SEND_BUFFER,
    SYS_RECV_MESSAGE,

    SYS_CREATE_SESSION,
    SYS_SUSPEND_SESSION,
    SYS_TERMINATE_SESSION,
    SYS_RESUME_SESSION,

    SYS_GET_DEVICE_INFO,
    SYS_CLAIM_DEVICE,
    SYS_EXPOSE_BAR,
    SYS_ACCEPT_BAR,
    SYS_PAIR_DEVICE,
    SYS_FREE_DEVICE,
    SYS_REGISTER_EVENT,
    SYS_TRIGGER_EVENT
} SyscallID;
