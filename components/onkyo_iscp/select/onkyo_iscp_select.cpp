#include "onkyo_iscp_select.h"
#include "../register_help.h"
#include "esphome/core/log.h"
#include <algorithm>
#include <cctype>
#include <utility>
#include <vector>

namespace esphome {
namespace onkyo_iscp {

static const char *const TAG = "onkyo_iscp.select";

namespace {

struct InputMapping {
  const char *name;
  const char *cmd;
};

constexpr InputMapping INPUT_MAPPINGS[] = {
    {"VIDEO1", reg::INPUT_VIDEO1},
    {"CBL/SAT", reg::INPUT_CBL_SAT},
    {"GAME", reg::INPUT_GAME},
    {"AUX", reg::INPUT_AUX},
    {"BD/DVD", reg::INPUT_BD_DVD},
    {"STRM BOX", reg::INPUT_STRM_BOX},
    {"TV", reg::INPUT_TV},
    {"PHONO", reg::INPUT_PHONO},
    {"CD", reg::INPUT_CD},
    {"FM", reg::INPUT_FM},
    {"NET", reg::INPUT_NET},
    {"BLUETOOTH", reg::INPUT_BLUETOOTH},
};

std::string to_upper(const std::string &str) {
  std::string out = str;
  std::transform(out.begin(), out.end(), out.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  return out;
}

const char *name_to_cmd(const std::string &name) {
  std::string upper = to_upper(name);
  for (const auto &entry : INPUT_MAPPINGS) {
    if (upper == entry.name) {
      return entry.cmd;
    }
  }
  return nullptr;
}

const char *cmd_to_name(const std::string &cmd) {
  std::string upper = to_upper(cmd);
  for (const auto &entry : INPUT_MAPPINGS) {
    if (upper == entry.cmd) {
      return entry.name;
    }
  }
  return nullptr;
}

}  // namespace

void OnkyoISCPSelect::setup() {
  if (this->parent_ != nullptr) {
    this->parent_->add_on_message_callback(
        [this](const std::string &msg) { this->on_message(msg); });
    this->parent_->send_command(reg::INPUT_QUERY);
  }
}

void OnkyoISCPSelect::dump_config() {
  LOG_SELECT("", "Onkyo ISCP Input Select", this);
}

void OnkyoISCPSelect::control(const std::string &value) {
  if (this->parent_ == nullptr)
    return;

  const char *cmd = name_to_cmd(value);
  if (cmd != nullptr) {
    this->parent_->send_command(cmd);
    this->publish_state(value);
  } else {
    ESP_LOGW(TAG, "Unbekannter Eingang: %s", value.c_str());
  }
}

void OnkyoISCPSelect::on_message(const std::string &message) {
  size_t pos = message.find("!1SLI");
  if (pos == std::string::npos || message.size() < pos + 7)
    return;

  std::string cmd = message.substr(pos, 7);
  const char *mapped_name = cmd_to_name(cmd);
  if (mapped_name == nullptr)
    return;

  // Prüfen, ob der gemappte Name in den konfigurierten YAML-Optionen enthalten ist
  for (const auto &opt : this->traits.get_options()) {
    if (to_upper(opt) == mapped_name) {
      this->publish_state(opt);
      return;
    }
  }
}

}  // namespace onkyo_iscp
}  // namespace esphome
