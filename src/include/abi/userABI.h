#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"


// ==========================================
// 7. User-Space Syscall Function ABI
// Register Map: RAX=ID, RDI=a1, RSI=a2, RDX=a3, R10=a4, R8=a5, R9=a6 -> RAX=ret
// ==========================================
// Memory & Segments
SGID     sys_create_segment(VirtualPage va_page, size_t count, bitmask16 flags);
bool     sys_set_segment_flags(SGID sgid, bitmask16 flags);
bool     sys_free_segment(SGID sgid);
SSID     sys_share_segment(uint32_t pin, SGID sgid, bitmask16 flags);
bool     sys_accept_segment(SSID ssid, uint32_t pin, VirtualPage va_page);
bool     sys_swap_segments(SGID sgid_1, SGID sgid_2);

// Processes & Permissions
PID      sys_create_process(SID sid, const ProcessControlForm *form);
bool     sys_terminate_process(PID pid);
bool     sys_suspend_process(PID pid);
bool     sys_resume_process(PID pid);
void     sys_exit(int64_t code);
bool     sys_check_permission(const CheckForm *form);

// Threads & Scheduling
TID      sys_create_thread(VirtualAddress entry_fn, SGID stack_sgid);
bool     sys_terminate_thread(TID tid);
bool     sys_suspend_thread(TID tid);
bool     sys_resume_thread(TID tid);
void     sys_yield(uint64_t nsec);

// IPC Channels
int64_t   sys_open_channel(VirtualPage va_page, Channel ch, const TID *tids, uint32_t tid_count);
int64_t   sys_send_argu(Channel ch, bool direct_message, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4);
int64_t   sys_send_buffer(Channel ch, const void *ptr, uint64_t bytes, bool direct_message);
size_t    sys_recv_message(Channel ch, void *buffer, size_t max_size);

// Sessions
SID      sys_create_session(const ChannelTranslationTable *table, const char *tag);
bool     sys_suspend_session(SID sid);
bool     sys_terminate_session(SID sid);
bool     sys_resume_session(SID sid);

// Hardware Multiplexer & Events
void     sys_get_device_info(DID did, DeviceInfo *out_info);
bool     sys_claim_device(DID did, const BarMappingRequestTable *table);
BARtoken sys_expose_bar(DID did, uint8_t bar_index, uint32_t pin);
bool     sys_accept_bar(BARtoken token, uint32_t pin, VirtualPage va);
bool     sys_pair_device(DID did, uint8_t bar_index, BARtoken token, uint32_t pin);
void     sys_free_device(DID did);
bool     sys_register_event(uint64_t event_id, void (*handler)(void));
bool     sys_trigger_event(uint64_t event_id, uint64_t arg);