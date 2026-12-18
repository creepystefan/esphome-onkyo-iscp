import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import select
from esphome.const import CONF_OPTIONS, ICON_AUDIO_VIDEO
from .. import CONF_ONKYO_ISCP_ID, OnkyoISCP, onkyo_iscp_ns

CODEOWNERS = ["@creepystefan"]
AUTO_LOAD = ["onkyo_iscp"]

OnkyoISCPSelect = onkyo_iscp_ns.class_(
    "OnkyoISCPSelect", select.Select, cg.Component
)

DEFAULT_OPTIONS = [
    "VIDEO1",
    "CBL/SAT",
    "GAME",
    "AUX",
    "BD/DVD",
    "STRM BOX",
    "TV",
    "PHONO",
    "CD",
    "FM",
    "NET",
    "BLUETOOTH",
]

CONFIG_SCHEMA = (
    select.select_schema(
        OnkyoISCPSelect,
        icon=ICON_AUDIO_VIDEO,
    )
    .extend(
        {
            cv.GenerateID(CONF_ONKYO_ISCP_ID): cv.use_id(OnkyoISCP),
            cv.Optional(CONF_OPTIONS, default=DEFAULT_OPTIONS): cv.All(
                cv.ensure_list(cv.string_strict), cv.Length(min=1)
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await select.new_select(config, options=config[CONF_OPTIONS])
    await cg.register_component(var, config)
    parent = await cg.get_variable(config[CONF_ONKYO_ISCP_ID])
    cg.add(var.set_parent(parent))
