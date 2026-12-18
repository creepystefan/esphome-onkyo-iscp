#include "onkyo_iscp_switch.h"
#include "../register_help.h"

namespace esphome {
namespace onkyo_iscp {

void OnkyoISCPSwitch::setup() {
  const char *cmd_on = (this->type_ == OnkyoSwitchType::MUTE) ? reg::MUTE_ON : reg::POWER_ON;
  const char *cmd_off = (this->type_ == OnkyoSwitchType::MUTE) ? reg::MUTE_OFF : reg::POWER_OFF;
  const char *cmd_query = (this->type_ == OnkyoSwitchType::MUTE) ? reg::MUTE_QUERY : reg::POWER_QUERY;

  this->parent_->add_on_message_callback([this, cmd_on, cmd_off](const std::string &msg) {
    if (msg.find(cmd_on) != std::string::npos) {
      this->publish_state(true);
    } else if (msg.find(cmd_off) != std::string::npos) {
      this->publish_state(false);
    }
  });
  this->parent_->send_command(cmd_query);
}

void OnkyoISCPSwitch::write_state(bool state) {
  const char *cmd_on = (this->type_ == OnkyoSwitchType::MUTE) ? reg::MUTE_ON : reg::POWER_ON;
  const char *cmd_off = (this->type_ == OnkyoSwitchType::MUTE) ? reg::MUTE_OFF : reg::POWER_OFF;

  this->parent_->send_command(state ? cmd_on : cmd_off);
  this->publish_state(state);
}

}  // namespace onkyo_iscp
}  // namespace esphome
