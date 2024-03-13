# List of library files exported by the component.
LIB_C_SRC       += ./components/spc58ecxx_low_level_drivers_component_rla/lib/src/spc5_lld.c \
                   ./components/spc58ecxx_low_level_drivers_component_rla/lib/src/spc5_edma.c \
                   ./components/spc58ecxx_low_level_drivers_component_rla/lib/src/serial_lld.c \
                   ./components/spc58ecxx_low_level_drivers_component_rla/lib/src/spc5_linflex.c \

LIB_CPP_SRC     +=

LIB_ASM_SRC     +=

LIB_INCLUDES    += ./components/spc58ecxx_low_level_drivers_component_rla/lib/include

APP_C_SRC       += \
                   ./components/spc58ecxx_low_level_drivers_component_rla/cfg/serial_lld_cfg.c \

APP_CPP_SRC     +=

APP_ASM_SRC     +=

APP_INCLUDES    += ./components/spc58ecxx_low_level_drivers_component_rla/cfg
