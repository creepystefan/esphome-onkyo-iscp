#pragma once

#include "esphome/core/component.h"
#include "esphome/components/select/select.h"
#include "../onkyo_iscp.h"
#include <string>

namespace esphome {
namespace onkyo_iscp {

class OnkyoISCPSelect : public select::Select, public Component {
 public:
  void set_parent(OnkyoISCP *parent) { this->parent_ = parent; }
  void setup() override;
  void dump_config() override;

 protected:
  OnkyoISCP *parent_{nullptr};
  void control(const std::string &value) override;
  void on_message(const std::string &message);
};

}  // namespace onkyo_iscp
}  // namespace esphome
