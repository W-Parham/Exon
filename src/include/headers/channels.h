#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"
#define MAX_CHANNEL_LISTENERS 32




typedef struct {
	Channel **channelLookUpTable; // Array of pointers to channels, each pointing to a channel struct
	uint32_t   numChannels;
} ChannelRegistry;


typedef struct channelObject {
    Channel  id;                                // Public handle: index | (generation << 32)
    TID      bound_tids[MAX_CHANNEL_LISTENERS]; // Inline array of listening threads
    uint32_t bound_count;                       // Current number of bound threads (0..32)
    uint32_t next_rr_index;                     // Round-robin cursor
    uint32_t generation;                        // Incremented on free to prevent stale handles
    uint8_t *buffer;                            // Shared ring-buffer for queued messages
    size_t   capacity;                          // Buffer capacity in bytes
    size_t   head;                              // Read offset
    size_t   tail;                              // Write offset
    bool     in_use;                            // Pool slot allocation flag
} channelObject;


bool    chan_open(Channel ch, TID *out_tid);
int8_t  chan_send_argu(Channel ch, bool direct_message, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4);
int8_t  chan_send_buffer(Channel ch, const void *ptr, uint64_t bytes, bool direct_message);
size_t  chan_recv_message(void *buffer, size_t max_size);