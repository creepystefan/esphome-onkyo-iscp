#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace esphome {
namespace onkyo_iscp {

// ============================================================================
// eISCP Protokoll-Header Konstanten (16 Bytes)
// ============================================================================
constexpr uint8_t EISCP_MAGIC[4] = {'I', 'S', 'C', 'P'};
constexpr uint8_t EISCP_HEADER_SIZE[4] = {0x00, 0x00, 0x00, 0x10};  // 16 Bytes
constexpr uint8_t EISCP_VERSION = 0x01;
constexpr uint8_t EISCP_RESERVED[3] = {0x00, 0x00, 0x00};

// Steuerzeichen
constexpr char ISCP_START_CHAR = '!';
constexpr char ISCP_UNIT_RECEIVER = '1';
constexpr uint8_t ISCP_EOF = 0x1A;

// ============================================================================
// Onkyo ISCP Register & Befehle
// ============================================================================
namespace reg {

// --- System Power (PWR) ---
constexpr const char *POWER_ON = "!1PWR01";
constexpr const char *POWER_OFF = "!1PWR00";
constexpr const char *POWER_QUERY = "!1PWRQSTN";

// --- Audio Muting (AMT) ---
constexpr const char *MUTE_ON = "!1AMT01";
constexpr const char *MUTE_OFF = "!1AMT00";
constexpr const char *MUTE_TOGGLE = "!1AMTTG";
constexpr const char *MUTE_QUERY = "!1AMTQSTN";

// --- Master Volume (MVL) ---
constexpr const char *VOLUME_UP = "!1MVLUP";
constexpr const char *VOLUME_DOWN = "!1MVLDOWN";
constexpr const char *VOLUME_QUERY = "!1MVLQSTN";

// --- Input Selector (SLI) ---
constexpr const char *INPUT_VIDEO1 = "!1SLI00";
constexpr const char *INPUT_CBL_SAT = "!1SLI01";
constexpr const char *INPUT_GAME = "!1SLI02";
constexpr const char *INPUT_AUX = "!1SLI03";
constexpr const char *INPUT_BD_DVD = "!1SLI10";
constexpr const char *INPUT_STRM_BOX = "!1SLI11";
constexpr const char *INPUT_TV = "!1SLI12";
constexpr const char *INPUT_PHONO = "!1SLI22";
constexpr const char *INPUT_CD = "!1SLI23";
constexpr const char *INPUT_FM = "!1SLI24";
constexpr const char *INPUT_NET = "!1SLI2B";
constexpr const char *INPUT_BLUETOOTH = "!1SLI2E";
constexpr const char *INPUT_QUERY = "!1SLIQSTN";

// --- Zone 2 Power (ZPW) ---
constexpr const char *ZONE2_POWER_ON = "!1ZPW01";
constexpr const char *ZONE2_POWER_OFF = "!1ZPW00";
constexpr const char *ZONE2_POWER_QUERY = "!1ZPWQSTN";

}  // namespace reg

// ============================================================================
// Hilfsfunktion: Baut ein vollständiges eISCP-Paket inkl. 16-Byte-Header
// ============================================================================
inline std::vector<uint8_t> build_eiscp_packet(const std::string &command) {
  std::string payload = command + "\r\n";
  uint32_t data_size = static_cast<uint32_t>(payload.size());

  std::vector<uint8_t> packet = {
      EISCP_MAGIC[0], EISCP_MAGIC[1], EISCP_MAGIC[2], EISCP_MAGIC[3],
      EISCP_HEADER_SIZE[0], EISCP_HEADER_SIZE[1], EISCP_HEADER_SIZE[2], EISCP_HEADER_SIZE[3],
      static_cast<uint8_t>((data_size >> 24) & 0xFF),
      static_cast<uint8_t>((data_size >> 16) & 0xFF),
      static_cast<uint8_t>((data_size >> 8) & 0xFF),
      static_cast<uint8_t>(data_size & 0xFF),
      EISCP_VERSION,
      EISCP_RESERVED[0], EISCP_RESERVED[1], EISCP_RESERVED[2]
  };

  packet.insert(packet.end(), payload.begin(), payload.end());
  return packet;
}

}  // namespace onkyo_iscp
}  // namespace esphome
