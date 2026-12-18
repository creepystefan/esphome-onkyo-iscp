#pragma once

#include "esphome/core/component.h"
#include "esphome/components/switch/switch.h"
#include "../onkyo_iscp.h"

namespace esphome {
namespace onkyo_iscp {

enum class OnkyoSwitchType {
  POWER,
  MUTE,
};

class OnkyoISCPSwitch : public switch_::Switch, public Component {
 public:
  void set_parent(OnkyoISCP *parent) { this->parent_ = parent; }
  void set_type(OnkyoSwitchType type) { this->type_ = type; }
  void setup() override;

 protected:
  OnkyoISCP *parent_{nullptr};
  OnkyoSwitchType type_{OnkyoSwitchType::POWER};
  void write_state(bool state) override;
};

}  // namespace onkyo_iscp
}  // namespace esphome
