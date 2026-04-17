# ================ Project Configuration ================
# 请务必完整阅读并理解《SPV15编程手册》的《用户工程模版说明》章节
# 参数书写请注意大小写		

# SoC型号，SDK用来确定资源规格，如SRAM大小等
SOC_NAME				:=	SPV15
# NOR FLAH容量，隐含单位为字节(Byte)，例如输入“256K”对应2Mb容量
SYSFLASH_SIZE			:=	2048K
# NOR FLASH供电方式，可选 NORVCC 或 IOVCC
SYSFLASH_POWER_SUPPLY	:=	NORVCC
# VCC供电电压范围，如果VCC最大电压超过了3.6v，选择"default"（用户需要在SDK配置IOVCC电压点），反之推荐选择"limited"（需要将IOVCC和VCC引脚外部短接，SDK将关闭IOVCC）
VCC_VOLT_RANGE			:=	limited
# 第三方静态库，可选，以空格分隔
THIRD_PARTY_LIBS		:=	

# ========================================================================= #
#  ___  ______________ _____   ___________ _____ _____ _____ _   _  _____ 	#
#  |  \/  |  _  | ___ \  ___| |  _  | ___ \_   _|_   _|  _  | \ | |/  ___|	#
#  | .  . | | | | |_/ / |__   | | | | |_/ / | |   | | | | | |  \| |\ `--. 	#
#  | |\/| | | | |    /|  __|  | | | |  __/  | |   | | | | | | . ` | `--. \	#
#  | |  | \ \_/ / |\ \| |___  \ \_/ / |     | |  _| |_\ \_/ / |\  |/\__/ /	#
#  \_|  |_/\___/\_| \_\____/   \___/\_|     \_/  \___/ \___/\_| \_/\____/ 	#
#																			#                
# ======================= 以下参数如果没有绝对必要，无需改动 =========================	#

# 用户程序编译优化等级，侧重速度推荐O2，侧重固件大小尝试Os
APP_OPTIMIZATION_LEVEL	:= 	Os

# "default"为SPV1x系列默认策略，支持通过上位机局部更新CPU程序；"packed"专门为小容量flash优化，尽可能释放更多空间用于媒体数据安置，但是不支持上位机"只更新CPU程序"功能。
FIRMWARE_LAYOUT_TYPE	:=	packed

# 音频打包工具输出的媒体文件
MEDIA_FILE_NAME			:=	media.dat
# MOD文件（限供spv12系列使用，其他SoC请在img文件夹下放置一个对应的空文件即可）
MOD_FILE_NAME			:=	mod.dat

# NOR颗粒参数
# SYSFLASH_DELAY_CHAIN 范围：0~31
SYSFLASH_DELAY_CHAIN	:=	23
# SYSFLASH_DUMMY_CYCLE 范围：0~15
SYSFLASH_DUMMY_CYCLE	:=	7
# SYSFLASH_READ_MODE 选择FLASH的读取命令：0->0xBB,1->0x3B,2->0x0B,3->0x03
SYSFLASH_READ_MODE		:=	1

# ================		     End          ================