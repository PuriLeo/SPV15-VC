#ifndef __VM_USER_H__
#define __VM_USER_H__

#include "vm.h"

extern vm_obj_t g_vm_obj;
extern vm_data_t g_vm_dat;

int32_t vm_init(vm_obj_t *p_vm_obj,uint32_t dev_index, void* p_vm_data,uint32_t vm_data_size,uint32_t addr, uint32_t size);
int32_t vm_modified(vm_obj_t* p_vm_obj);
int32_t vm_write(vm_obj_t* p_vm_obj);
int32_t vm_clear(vm_obj_t* p_vm_obj);

#endif /* __VM_USER_H__ */
