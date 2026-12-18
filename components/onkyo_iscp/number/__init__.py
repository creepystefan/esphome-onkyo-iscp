import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import number
from esphome.const import (
    CONF_ID,
    CONF_MAX_VALUE,
    CONF_MIN_VALUE,
    CONF_STEP,
    ICON_VOLUME_HIGH,
)
from .. import CONF_ONKYO_ISCP_ID, OnkyoISCP, onkyo_iscp_ns

DEPENDENCIES = ["onkyo_iscp"]

OnkyoISCPNumber = onkyo_iscp_ns.class_(
    "OnkyoISCPNumber", number.Number, cg.Component
)

CONFIG_SCHEMA = (
    number.number_schema(
        OnkyoISCPNumber,
        icon=ICON_VOLUME_HIGH,
    )
    .extend(
        {
            cv.GenerateID(CONF_ONKYO_ISCP_ID): cv.use_id(OnkyoISCP),
            cv.Optional(CONF_MIN_VALUE, default=0): cv.float_,
            cv.Optional(CONF_MAX_VALUE, default=80): cv.float_,
            cv.Optional(CONF_STEP, default=1): cv.positive_float,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await number.new_number(
        config,
        min_value=config[CONF_MIN_VALUE],
        max_value=config[CONF_MAX_VALUE],
        step=config[CONF_STEP],
    )
    await cg.register_component(var, config)
    parent = await cg.get_variable(config[CONF_ONKYO_ISCP_ID])
    cg.add(var.set_parent(parent))
