import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import switch
from esphome.const import CONF_POWER, CONF_NAME
from .. import onkyo_iscp_ns, OnkyoISCP, CONF_ONKYO_ISCP_ID

CODEOWNERS = ["@creepystefan"]
AUTO_LOAD = ["onkyo_iscp"]

CONF_MUTE = "mute"

OnkyoISCPSwitch = onkyo_iscp_ns.class_(
    "OnkyoISCPSwitch", switch.Switch, cg.Component
)

OnkyoSwitchType = onkyo_iscp_ns.enum("OnkyoSwitchType", is_class=True)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_ONKYO_ISCP_ID): cv.use_id(OnkyoISCP),
        cv.Optional(CONF_POWER): switch.switch_schema(OnkyoISCPSwitch).extend(
            {
                cv.Optional(CONF_NAME, default="Onkyo Power"): cv.string,
            }
        ),
        cv.Optional(CONF_MUTE): switch.switch_schema(OnkyoISCPSwitch).extend(
            {
                cv.Optional(CONF_NAME, default="Onkyo Mute"): cv.string,
            }
        ),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_ONKYO_ISCP_ID])

    if power_config := config.get(CONF_POWER):
        var = await switch.new_switch(power_config)
        await cg.register_component(var, power_config)
        cg.add(var.set_parent(parent))
        cg.add(var.set_type(OnkyoSwitchType.POWER))

    if mute_config := config.get(CONF_MUTE):
        var = await switch.new_switch(mute_config)
        await cg.register_component(var, mute_config)
        cg.add(var.set_parent(parent))
        cg.add(var.set_type(OnkyoSwitchType.MUTE))
