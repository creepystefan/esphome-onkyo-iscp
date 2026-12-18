#include "onkyo_iscp_number.h"
#include "../register_help.h"
#include "esphome/core/log.h"
#include <cstdio>
#include <cstdlib>

namespace esphome {
namespace onkyo_iscp {

static const char *const TAG = "onkyo_iscp.number";

void OnkyoISCPNumber::setup() {
  if (this->parent_ != nullptr) {
    this->parent_->add_on_message_callback(
        [this](const std::string &msg) { this->on_message(msg); });
    // Aktuelle Lautstaerke beim Start abfragen
    this->parent_->send_command(reg::VOLUME_QUERY);
  }
}

void OnkyoISCPNumber::dump_config() {
  LOG_NUMBER("", "Onkyo ISCP Volume", this);
}

void OnkyoISCPNumber::control(float value) {
  if (this->parent_ == nullptr)
    return;

  uint8_t vol = static_cast<uint8_t>(value);
  char cmd[10];
  snprintf(cmd, sizeof(cmd), "!1MVL%02X", vol);

  this->parent_->send_command(cmd);
  this->publish_state(vol);
}

void OnkyoISCPNumber::on_message(const std::string &message) {
  // Sucht nach "!1MVL" im empfangenen String (ignoriert vorangestellte Header-Bytes)
  size_t pos = message.find("!1MVL");
  if (pos == std::string::npos || message.size() < pos + 7)
    return;

  std::string hex_val = message.substr(pos + 5, 2);
  char *endptr = nullptr;
  long vol = strtol(hex_val.c_str(), &endptr, 16);

  if (endptr != hex_val.c_str() && *endptr == '\0') {
    this->publish_state(static_cast<float>(vol));
  }
}

}  // namespace onkyo_iscp
}  // namespace esphome
