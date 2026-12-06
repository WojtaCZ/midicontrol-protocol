#ifndef PROTOCOL_TYPES_HPP
#define PROTOCOL_TYPES_HPP

#include <cstdint>
#include "protocol/constants.hpp"

namespace protocol {

	enum class MsgType : uint8_t {
		ACK                = 0x01,
		NAK                = 0x02,

		PLAY_SONG          = 0x10,
		STOP_SONG          = 0x11,
		RECORD_SONG        = 0x12,
		NOW_PLAYING_INFO   = 0x13,
		REPLAY_ANCHOR      = 0x14, // remote → PC: "add verse" — play the current verse once more after it ends; no payload
		EMERGENCY_OFF      = 0x15, // remote → base, then base → PC (forwarded once): emergency abort (protocol v2); no payload; ACKed

		GET_SONG_LIST      = 0x20,
		SONG_LIST_RESP     = 0x21,

		SIGNAL_PLAYING     = 0x30,
		SIGNAL_RECORDING   = 0x31,
		SIGNAL_STOPPED     = 0x32,
		SIGNAL_ANCHOR      = 0x33, // PC → remote: playback entered a section; payload = null-terminated ASCII label ("Sloka 2")
		SIGNAL_INFO        = 0x34, // PC/Base → remote (v2): payload [flags u8], see SIGNAL_INFO_* in protocol/constants.hpp; ACKed state message
		SIGNAL_STARTING    = 0x35, // PC → remote (v3): play accepted, organ warming up; payload = ASCII song code (no NUL needed); the base observes it in transit

		SET_CURRENT        = 0x40,

		GET_STATUS         = 0x50,
		STATUS_RESP        = 0x51,
		GET_INFO           = 0x52, // PC → node: empty; ACKed, answered with INFO_RESP
		INFO_RESP          = 0x53, // node → PC: TLV fields (see protocol/info.hpp)

		KEEPALIVE          = 0x60,
		KEEPALIVE_ACK      = 0x61,

		// Firmware update (OTA over BLE for the remote, USB for the base)
		FW_UPDATE_START    = 0x70, // payload: target(1) + size(4) + crc32(4) + version[...]
		FW_UPDATE_DATA     = 0x71, // payload: offset(4) + chunk(<=120)
		FW_UPDATE_END      = 0x72, // finalize + verify; device applies/reboots
		FW_UPDATE_STATUS   = 0x73, // device -> PC progress / result
		ENTER_BOOTLOADER   = 0x74, // base only: app reboots into its USB bootloader

		// Diagnostics (see protocol/diag.hpp)
		DIAG_GET           = 0x80, // PC → node: payload [cursor u16 LE]; ACKed
		DIAG_RESP          = 0x81, // node → PC: [boot_id u16, next_cursor u16, n u8, n × 12 B record], n ≤ 8

		// BLE pairing confirmation between the base and the remote (see protocol/pairing.hpp); never forwarded to the PC, not ACKed
		PAIR_REQ           = 0x90, // base → remote: [ver u8, nonceB[4]]
		PAIR_RSP           = 0x91, // remote → base: [ver u8, nonceR[4]]
		PAIR_CONFIRM       = 0x92, // both ways: [accept u8, code u32 LE]
	};

	// FW_UPDATE_STATUS payload codes (single byte)
	enum class FwStatus : uint8_t {
		READY      = 0x00, // ready to receive (response to FW_UPDATE_START)
		IN_PROGRESS= 0x01,
		CRC_OK     = 0x02, // image verified, will apply now
		CRC_FAIL   = 0x03,
		WRITE_ERROR= 0x04,
		BAD_SIZE   = 0x05,
	};

	enum class NakReason : uint8_t {
		UNKNOWN_MSG        = 0x01,
		INVALID_PAYLOAD    = 0x02,
		CRC_ERROR          = 0x03,
		BUSY               = 0x04,
		NOT_PLAYING        = 0x05, // command needs active playback (REPLAY_ANCHOR)
		UNREACHABLE        = 0x06, // base: destination node not connected, packet not forwarded
		NOT_FOUND          = 0x07, // PC: song code not in library
		NO_TRANSFER        = 0x08, // FW_UPDATE_DATA/END without an active transfer (never START-ed, or the device reset): final, not retried
	};

	struct Packet {
		uint8_t source;
		uint8_t dest;
		uint8_t packetId;
		MsgType msgType;
		uint8_t payload[MAX_PAYLOAD_SIZE];
		uint8_t payloadLen;
	};

} // namespace protocol

#endif
