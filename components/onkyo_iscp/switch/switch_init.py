import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import switch
from esphome.const import CONF_TYPE
from .. import onkyo_iscp_ns, OnkyoISCP, CONF_ONKYO_ISCP_ID

CODEOWNERS = ["@creepystefan"]
AUTO_LOAD = ["onkyo_iscp"]

OnkyoISCPSwitch = onkyo_iscp_ns.class_(
    "OnkyoISCPSwitch", switch.Switch, cg.Component
)

OnkyoSwitchType = onkyo_iscp_ns.enum("OnkyoSwitchType", is_class=True)
SWITCH_TYPES = {
    "power": OnkyoSwitchType.POWER,
    "mute": OnkyoSwitchType.MUTE,
}

CONFIG_SCHEMA = (
    switch.switch_schema(OnkyoISCPSwitch)
    .extend(
        {
            cv.GenerateID(CONF_ONKYO_ISCP_ID): cv.use_id(OnkyoISCP),
            cv.Optional(CONF_TYPE, default="power"): cv.enum(SWITCH_TYPES, lower=True),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await switch.new_switch(config)
    await cg.register_component(var, config)
    parent = await cg.get_variable(config[CONF_ONKYO_ISCP_ID])
    cg.add(var.set_parent(parent))
    cg.add(var.set_type(config[CONF_TYPE]))
