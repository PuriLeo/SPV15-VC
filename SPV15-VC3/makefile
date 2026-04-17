include ./configure.mk

# --------------------------------------------------------		

# ================	   DO NOT MODIFY	  ================
ifeq ($(strip $(SYSFLASH_POWER_SUPPLY)), NORVCC)
	SYSFLASH_USE_NORVCC	:= 1
endif

ifeq ($(strip $(SYSFLASH_POWER_SUPPLY)), IOVCC)
	SYSFLASH_USE_NORVCC	:= 0
endif

ifeq ($(strip $(VCC_VOLT_RANGE)), default)
	LIMITED_VCC_VOLT_RANGE	:= 0
endif

ifeq ($(strip $(VCC_VOLT_RANGE)), limited)
	LIMITED_VCC_VOLT_RANGE	:= 1
endif

ifeq ($(strip $(SOC_NAME)), SPV17)
	SOC_INDEX			:=	17	
	SRAM_SIZE			:=	16K
	LDS					:=	./kss/cpu/lds/lds_template_spv1x_57_$(strip $(FIRMWARE_LAYOUT_TYPE)).ld
endif

ifeq ($(strip $(SOC_NAME)), SPV15)
	SOC_INDEX			:=	15	
	SRAM_SIZE			:=	20K
	LDS					:=	./kss/cpu/lds/lds_template_spv1x_57_$(strip $(FIRMWARE_LAYOUT_TYPE)).ld
endif

SDK_VERSION				:=	v1.0.4
SYSFLASH_PARAMETERS		:=	$(shell echo $$((($(SYSFLASH_DUMMY_CYCLE)<<0)|($(SYSFLASH_DELAY_CHAIN)<<7)|($(SYSFLASH_READ_MODE)<<13))))
SYSFLASH_CONFIG			:=	$(shell printf "0x%x" $(SYSFLASH_PARAMETERS))
SDK_INFO				:=	$(SDK_VERSION)-$(strip $(FIRMWARE_LAYOUT_TYPE))-$(strip $(SOC_NAME))-FW@$(strip $(SYSFLASH_SIZE))-$(strip $(SYSFLASH_POWER_SUPPLY))-$(strip $(VCC_VOLT_RANGE))-ROM-$(SYSFLASH_CONFIG)
SHELL					:=	bash.exe
CROSS_COMPILE_PREFIX	:=	riscv64-unknown-elf-
CC						:=	gcc
BUILD_DIR				:=	./debug
OUTPUT_DIR				:=	./output
IMAGE_DIR				:=	./img
PROJECT_NAME				:=  $(shell grep -m 1 "<name>" .project | sed -E 's/.*<name>(.*)<\/name>.*/\1/')
TARGET					:=	$(OUTPUT_DIR)/$(PROJECT_NAME).elf
DUMP					:=	$(OUTPUT_DIR)/$(PROJECT_NAME).lst
BURN					:=	$(OUTPUT_DIR)/$(PROJECT_NAME).bin
KSS_LIB_NAMES				:=  tsps src_api dsm mpeg2 s1a midi ima wav vbs ops ae sydfs sdcpfat vm touchkey adkey dsp flash_api runtime cpu
NULLSTRING				:=
SPACE					:=	$(NULLSTRING) #end
VERSION_XMARK				:=	"$(subst $(SPACE),^,$(patsubst %,(_version_%), $(strip $(KSS_LIB_NAMES))))"

uniq = $(shell echo "$(1)" | tr ' ' '\n' | sort -u | tr '\n' ' ')

SRC_PATH				:=	$(call uniq, $(dir $(shell find -L . -name *.[cS])))
HEADER_PATH				:=	$(call uniq, $(dir $(shell find -L . -name *.h)))
LIB_PATH				:=  $(call uniq, $(dir $(shell find -L . -name *.a)))

CFLAGS					:=	-march=rv32imc_zicond_zca_zcb_zcmp_zcmt_zba_zbb_zbs \
							-mabi=ilp32 \
							-mtune=nuclei-200-series \
							-mcmodel=medlow \
							-msmall-data-limit=64 \
							-mstrict-align \
							-mno-save-restore \
							-$(APP_OPTIMIZATION_LEVEL) \
							-fmessage-length=0 \
							-fsigned-char \
							-ffunction-sections \
							-fdata-sections \
							-fno-common \
							-fno-builtin-memcpy \
							-fno-builtin-memset \
							-fno-builtin-strcmp \
							-fno-builtin-strlen \
							-fno-builtin-strcpy \
							-fno-builtin-strncmp \
							-Wall \
							-g3 \
							-std=gnu11 \
							-falign-functions=4 \
							-falign-loops=4 \
							-fstrict-volatile-bitfields \
							-fno-jump-tables \
							-mshorten-memrefs \
							-D__PROJ_NAME__=$(strip \"[$(PROJECT_NAME)]\") \
							-D__SDK_INFO__=$(strip \"[$(SDK_INFO)]\") \
							-DSYSFLASH_USE_NORVCC=$(strip $(SYSFLASH_USE_NORVCC)) \
							-DMEDIA_FILE_NAME=$(strip $(MEDIA_FILE_NAME)) \
							-DMOD_FILE_NAME=$(strip $(MOD_FILE_NAME)) \
							-DSOC_INDEX=$(strip $(SOC_INDEX)) \
							-DLIMITED_VCC_VOLT_RANGE=$(strip $(LIMITED_VCC_VOLT_RANGE)) \
							-flto

LDFLAGS					:=	-nostartfiles \
							--verbose \
							-Xlinker --gc-sections \
							-Xlinker --no-warn-rwx-segments\
							-Xlinker --check-sections \
							-Xlinker --print-memory-usage \
							-Xlinker --defsym=__sys_flash_size=$(strip $(SYSFLASH_SIZE)) \
							-Xlinker --defsym=__soc_parameters=$(strip $(SYSFLASH_PARAMETERS)) \
							-Xlinker --defsym=__sram_size=$(strip $(SRAM_SIZE)) \
							-Xlinker --defsym=__version_xmark=$(VERSION_XMARK) \
							-Xlinker --wrap=__udivdi3 \
							
CINCLUDES				:=	$(addprefix -I, $(HEADER_PATH))
LIB_SEARCH_PATH			:=	$(addprefix -L, $(LIB_PATH))
LIBS					:=	$(foreach dir, $(LIB_PATH), $(wildcard $(dir)*.a))
HEADERS					:=	$(foreach dir, $(HEADER_PATH), $(wildcard $(dir)*.h))
SRCS					:=	$(foreach dir, $(SRC_PATH), $(wildcard $(dir)*.c))
ASMS					:=	$(filter-out ./kss/cpu/mount.S, $(foreach dir, $(SRC_PATH), $(wildcard $(dir)*.S)))
OBJS_C					:=	$(addprefix $(BUILD_DIR)/, $(SRCS:.c=.o))
OBJS_ASM				:=	$(addprefix $(BUILD_DIR)/, $(ASMS:.S=.o))
OBJS					:=	$(OBJS_ASM) $(OBJS_C)
OBJ_MOUNT				:=	$(BUILD_DIR)/kss/cpu/mount.o
DEPS					:=	$(OBJS:.o=.d)

-include $(DEPS)

.PHONY: all clean prebuild

prebuild:
	@echo "Prebuild runs..."
	@echo "Check compiler version:"
	@$(CROSS_COMPILE_PREFIX)$(CC) -dumpversion
	@echo "Force renew all resource images..."
	$(shell touch "$(IMAGE_DIR)/$(MEDIA_FILE_NAME)")
	$(shell touch "$(IMAGE_DIR)/$(MOD_FILE_NAME)")
	@echo "Prebuild completed..."
	@echo " "

all: prebuild $(TARGET) $(BURN) $(DUMP)
	$(info [Summary])
	$(info <Project           > [$(PROJECT_NAME)])
	$(info <SDK Configuration > [$(SDK_INFO)])


clean:
	@echo 'Cleaning all build outputs'
	@rm -rf $(OUTPUT_DIR) $(BUILD_DIR)
	@echo 'Clean complete'
	@echo ' '

$(DUMP): $(TARGET)
	@echo 'Invoking: GNU RISC-V Cross Create Listing'
	@$(CROSS_COMPILE_PREFIX)objdump --source --all-headers --demangle --wide -M no-aliases $(TARGET) > $(DUMP)
	@echo 'Finished building: $@'
	@echo ' '
	
$(BURN): $(TARGET)
	@echo 'Invoking: GNU RISC-V Cross Create Flash Image'
	$(CROSS_COMPILE_PREFIX)objcopy -S -O binary $(TARGET) $(BURN)
	@echo 'Finished building: $@'
	@echo ' '
		
$(TARGET): $(OBJ_MOUNT) $(OBJS) $(LDS) $(LIBS)
	@echo 'Building target: $@'
	@echo 'Invoking: GNU RISC-V Cross C Linker'
	@mkdir -p $(dir $@)
	@$(file >$(BUILD_DIR)/linkcl.rsp, $(OBJS))
	$(CROSS_COMPILE_PREFIX)$(CC) $(CFLAGS) -T$(LDS) $(LDFLAGS) $(LIB_SEARCH_PATH) --specs=nano.specs -o $(TARGET) $(OBJ_MOUNT) @$(BUILD_DIR)/linkcl.rsp $(addprefix -l, $(strip $(THIRD_PARTY_LIBS))) $(addprefix -lkss_, $(KSS_LIB_NAMES))
	@echo 'Finished building target: $@'
	@echo ' '

$(OBJ_MOUNT): ./kss/cpu/mount.S $(IMAGE_DIR)/$(MEDIA_FILE_NAME) $(IMAGE_DIR)/$(MOD_FILE_NAME)
	@echo 'Repacking the resource images into: $@'
	@mkdir -p $(BUILD_DIR)/kss/cpu
	$(CROSS_COMPILE_PREFIX)$(CC) $(CFLAGS) -I$(IMAGE_DIR) -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo ' '	

$(OBJS_ASM): $(BUILD_DIR)/%.o: %.S $(HEADERS) 
	@echo 'Building file: $<'
	@echo 'Invoking: GNU RISC-V Cross C Assembler'
	@mkdir -p $(dir $@)
	$(CROSS_COMPILE_PREFIX)$(CC) $(CFLAGS) -I$(IMAGE_DIR) -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

$(OBJS_C): $(BUILD_DIR)/%.o: %.c $(HEADERS) 
	@echo 'Building file: $<'
	@echo 'Invoking: GNU RISC-V Cross C Compiler'
	@mkdir -p $(dir $@)
	$(CROSS_COMPILE_PREFIX)$(CC) $(CFLAGS) $(CINCLUDES) -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '