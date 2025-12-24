#pragma once
#include <stdint.h>

#define NUT_MAGIC "NUT0"
#define NUT_MAGIC_LEN 4

// Message types
#define MSG_TEXT      0x01
#define MSG_FILE_META 0x02
#define MSG_FILE_CHUNK 0x03
#define MSG_FILE_DONE 0x04
#define MSG_PING      0x05
#define MSG_PONG      0x06
#define MSG_ERROR     0x07

// Safety limits
#define MAX_PAYLOAD (10 * 1024 * 1024)  // 10MB
