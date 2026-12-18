#pragma once

#include "esphome/core/component.h"
#include "esphome/components/number/number.h"
#include "../onkyo_iscp.h"

namespace esphome {
namespace onkyo_iscp {

class OnkyoISCPNumber : public number::Number, public Component {
 public:
  void setup() override;
  void dump_config() override;

  void set_parent(OnkyoISCP *parent) { this->parent_ = parent; }

 protected:
  void control(float value) override;
  void on_message(const std::string &message);

  OnkyoISCP *parent_{nullptr};
};

}  // namespace onkyo_iscp
}  // namespace esphome
