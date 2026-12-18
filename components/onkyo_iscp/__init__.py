import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart
from esphome.const import CONF_ID, CONF_PORT, CONF_UART_ID
from esphome.core import CORE

CODEOWNERS = ["@creepystefan"]
DEPENDENCIES = ["uart"]
MULTI_CONF = True

ONKYO_DEFAULT_PORT = 60128

onkyo_iscp_ns = cg.esphome_ns.namespace("onkyo_iscp")
OnkyoISCP = onkyo_iscp_ns.class_("OnkyoISCP", uart.UARTDevice, cg.Component)

CONF_ONKYO_ISCP_ID = "onkyo_iscp_id"

CONFIG_SCHEMA = (
    cv.Schema({cv.GenerateID(): cv.declare_id(OnkyoISCP)})
    .extend(uart.UART_DEVICE_SCHEMA)
    .extend(cv.COMPONENT_SCHEMA)
)

def _final_validate(config):
    uart_id = config[CONF_UART_ID]
    # Durchsucht alle konfigurierten tcp_uart-Instanzen nach der passenden ID
    for tcp_uart_conf in CORE.config.get("tcp_uart", []):
        if tcp_uart_conf[CONF_ID] == uart_id:
            tcp_uart_conf[CONF_PORT] = ONKYO_DEFAULT_PORT
    return config

FINAL_VALIDATE_SCHEMA = _final_validate

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)
