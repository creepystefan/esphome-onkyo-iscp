#include "onkyo_iscp.h"
#include "register_help.h"
#include "esphome/core/log.h"

namespace esphome {
namespace onkyo_iscp {

//static const char *const TAG = "onkyo_iscp";
ESPHOME_LOG_TAG(TAG, "onkyo_iscp");

void OnkyoISCP::dump_config() {
  ESP_LOGCONFIG(TAG, "Onkyo ISCP Hub");
}

void OnkyoISCP::send_command(const std::string &command) {
  auto packet = build_eiscp_packet(command);
  this->write_array(packet);
}

void OnkyoISCP::loop() {
  while (this->available() > 0) {
    uint8_t byte;
    if (this->read_byte(&byte)) {
      if (byte >= 0x20 && byte <= 0x7E) {
        this->rx_buffer_ += static_cast<char>(byte);
        if (this->rx_buffer_.size() > 128) {
          this->rx_buffer_.clear();
        }
      } else if (byte == '\r' || byte == '\n' || byte == ISCP_EOF) {
        if (!this->rx_buffer_.empty()) {
          for (auto &cb : this->callbacks_) {
            cb(this->rx_buffer_);
          }
          this->rx_buffer_.clear();
        }
      }
    }
  }
}

}  // namespace onkyo_iscp
}  // namespace esphome
