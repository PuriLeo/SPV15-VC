#include "vm_api.h"
#include "errno-base.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[vm]"
#include "log.h"
#include "app_config.h"

#if VM_EN > 0

vm_obj_t g_vm_obj;
vm_data_t g_vm_dat;

#define	vm_init_api(p_vm_obj,dev_index,p_vm_data,vm_data_size,addr,size)	\
	kss_vm_init((p_vm_obj),(dev_index),(p_vm_data),(vm_data_size),(addr),(size))

#define	vm_modified_api(p_vm_obj)	kss_vm_modified((p_vm_obj))
#define	vm_write_api(p_vm_obj)		kss_vm_write((p_vm_obj))
#define	vm_clear_api(p_vm_obj)		kss_vm_clear((p_vm_obj))

#else

#define	vm_init_api(p_vm_obj,dev_index,p_vm_data,vm_data_size,addr,size)	(-E_VM_NOT_EN)
#define	vm_modified_api(p_vm_obj)	(-E_VM_NOT_EN)
#define	vm_write_api(p_vm_obj)		(-E_VM_NOT_EN)
#define	vm_clear_api(p_vm_obj)			(-E_VM_NOT_EN)

#endif

int32_t vm_init(vm_obj_t *p_vm_obj,uint32_t dev_index, void* p_vm_data,uint32_t vm_data_size,uint32_t addr, uint32_t size)
{
	return vm_init_api(p_vm_obj,dev_index,p_vm_data,vm_data_size,addr,size);
}

int32_t vm_modified(vm_obj_t* p_vm_obj)
{
	return vm_modified_api(p_vm_obj);
}

int32_t vm_write(vm_obj_t* p_vm_obj)
{
	return vm_write_api(p_vm_obj);
}

int32_t vm_clear(vm_obj_t* p_vm_obj)
{
	return vm_clear_api(p_vm_obj);
}

