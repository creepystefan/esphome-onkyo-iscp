#pragma once

#include "esphome/core/component.h"
#include "esphome/components/uart/uart.h"
#include <functional>
#include <string>
#include <vector>

namespace esphome {
namespace onkyo_iscp {

class OnkyoISCP : public uart::UARTDevice, public Component {
 public:
  void loop() override;
  void dump_config() override;

  // Zentrale Methode zum Verpacken (Header + Register) und Senden
  void send_command(const std::string &command);

  // Ermöglicht Sub-Komponenten, eingehende Antworten zu empfangen
  void add_on_message_callback(std::function<void(const std::string &)> &&callback) {
    this->callbacks_.push_back(std::move(callback));
  }

 protected:
  std::string rx_buffer_;
  std::vector<std::function<void(const std::string &)>> callbacks_;
};

}  // namespace onkyo_iscp
}  // namespace esphome
