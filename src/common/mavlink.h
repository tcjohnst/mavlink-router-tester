#pragma once

#pragma GCC diagnostic push
/*
 * All structs in mavlink are packed since they are "on-the-wire" definition,
 * but then pymavlink generates helper functions that take the address of
 * members of those structs - that's not good, but there's nothing we can do,
 * so shut up the warnings.
 *
 * Unaligned access is generally slower, but should work in most of today
 * platforms, so this is not harmful. Also, pymavlink supposedly uses just
 * memcpy() to access the fields so, but if you have a variant of sparc,
 * mips, arm, etc that doesn't silently handle unaligned access,
 * you may be interested checking case by case in mavlink/pymavlink.
 */
#if defined(HAVE_WADDRESS_OF_PACKED_MEMBER) && HAVE_WADDRESS_OF_PACKED_MEMBER
#    pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#endif
#include <mavlink.h>

/*
 * Some MAVLink dialects used in downstream builds do not provide the
 * ArduPilot-specific remote-log message or command enums. Provide minimal
 * compatibility shims so mavlink-router can compile; unsupported features
 * become inert at runtime.
 */
#ifndef MAV_CMD_DO_SET_MODE
#define MAV_CMD_DO_SET_MODE 176
#endif

#ifndef MAV_CMD_COMPONENT_ARM_DISARM
#define MAV_CMD_COMPONENT_ARM_DISARM 400
#endif

#ifndef MAV_CMD_NAV_LAND
#define MAV_CMD_NAV_LAND 21
#endif

#ifndef MAV_CMD_LOGGING_START
#define MAV_CMD_LOGGING_START 2510
#endif

#ifndef MAV_CMD_LOGGING_STOP
#define MAV_CMD_LOGGING_STOP 2511
#endif

#ifndef MAV_CMD_ARM_AUTHORIZATION_REQUEST
#define MAV_CMD_ARM_AUTHORIZATION_REQUEST 3001
#endif

#ifndef MAVLINK_MSG_ID_REMOTE_LOG_DATA_BLOCK
#define MAVLINK_MSG_ID_REMOTE_LOG_DATA_BLOCK 184
#define MAVLINK_MSG_REMOTE_LOG_DATA_BLOCK_FIELD_DATA_LEN 200

typedef struct __mavlink_remote_log_data_block_t {
	uint32_t seqno;
	uint8_t target_system;
	uint8_t target_component;
	uint8_t data[MAVLINK_MSG_REMOTE_LOG_DATA_BLOCK_FIELD_DATA_LEN];
} mavlink_remote_log_data_block_t;

#ifndef MAV_REMOTE_LOG_DATA_BLOCK_START
#define MAV_REMOTE_LOG_DATA_BLOCK_START 0
#endif

#ifndef MAV_REMOTE_LOG_DATA_BLOCK_STOP
#define MAV_REMOTE_LOG_DATA_BLOCK_STOP 1
#endif

#ifndef MAV_REMOTE_LOG_DATA_BLOCK_ACK
#define MAV_REMOTE_LOG_DATA_BLOCK_ACK 2
#endif

#ifndef MAV_REMOTE_LOG_DATA_BLOCK_NACK
#define MAV_REMOTE_LOG_DATA_BLOCK_NACK 3
#endif

static inline uint16_t mavlink_msg_remote_log_block_status_pack(uint8_t system_id,
																uint8_t component_id,
																mavlink_message_t *msg,
																uint8_t target_system,
																uint8_t target_component,
																uint32_t seqno,
																uint8_t status)
{
	(void)system_id;
	(void)component_id;
	(void)msg;
	(void)target_system;
	(void)target_component;
	(void)seqno;
	(void)status;
	return 0;
}
#endif
#pragma GCC diagnostic pop
