/****************************************************************************
 * Resource Section Definitions												*
 ****************************************************************************/
#define VAL(str) #str
#define TOSTRING(str) VAL(str)

	.section .media, "a"
	.balign 4
	.globl _media_file
_media_file:
	.incbin TOSTRING(MEDIA_FILE_NAME)

	.section .mod, "a"
	.balign 4
	.globl _mod_file
_aimod_file:
	.incbin TOSTRING(MOD_FILE_NAME)

/****************************************************************************
 * SDK Version																*
 ****************************************************************************/

	.section .version, "a", @progbits
	.globl _version_sdk
_version_sdk:
	.string __PROJ_NAME__
	.string __SDK_INFO__
	.size _version_sdk,.-_version_sdk



