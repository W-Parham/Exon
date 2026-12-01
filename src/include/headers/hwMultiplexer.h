#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"
#define MAX_PCIE_BARS 6

// ==========================================
// 1. Hardware BAR & Device Descriptors (Private to Kernel)
// ==========================================
typedef struct DeviceBAR {
    uint64_t phys_base;      // Physical MMIO or I/O port base address
    uint64_t size;           // Size of the BAR region in bytes
    uint8_t  bar_index;      // 0 through 5
    bool     is_mmio;        // true = Memory-Mapped I/O (uses UC PAT), false = Port I/O
    bool     is_64bit;       // true = 64-bit BAR (consumes two 32-bit BAR slots)
    bool     is_mapped;      // Currently mapped into owner's AddressSpace
} DeviceBAR;

typedef struct DeviceDescriptor {
    DID       did;                  // Unique Device Handle
    PID       owner_pid;            // 0 if unclaimed, otherwise owning driver's PID
    uint16_t  vendor_id;            // PCI Vendor ID
    uint16_t  device_id;            // PCI Device ID
    uint8_t   bus;                  // PCI Bus
    uint8_t   slot;                 // PCI Device/Slot
    uint8_t   func;                 // PCI Function
    uint8_t   irq_vector;           // Assigned hardware interrupt vector
    DeviceBAR bars[MAX_PCIE_BARS];  // Hardware BARs probed at boot
} DeviceDescriptor;

// ==========================================
// 2. Cross-Process BAR Sharing & Event Records
// ==========================================
typedef struct ExposedBarEntry {
    BARtoken token;          // Public token returned by ExposeBar
    DID      did;            // Source device
    uint8_t  bar_index;      // Exposed BAR (0-5)
    uint8_t  _pad[3];
    uint32_t pin;            // Security PIN required by AcceptBar / pairDevice
    bool     active;
} ExposedBarEntry;

typedef struct HardwareEventBinding {
    uint64_t event_id;       // Hardware IRQ or custom software event ID
    PID      target_pid;     // Process that registered the handler
    TID      target_tid;     // Thread to notify/wake
    uint64_t handler_va;     // User-space *Fn callback address
    bool     active;
} HardwareEventBinding;

// ==========================================
// 3. Hardware Multiplexer Prototypes
// ==========================================
void              hw_init(void);
DeviceDescriptor *hw_resolve_did(DID did);
void              hw_get_device_info(DID did, void *buffer);
bool              hw_claim_device(PID caller, DID did,BarMappingRequestTable *table);
BARtoken          hw_expose_bar(PID caller, DID did, uint8_t bar_index, uint32_t pin);
bool              hw_accept_bar(PID caller, BARtoken token, uint32_t pin, VirtualAddress va);
bool              hw_pair_device(PID caller, DID did, uint8_t bar_index, BARtoken token, uint32_t pin);
void              hw_free_device(PID caller, DID did);