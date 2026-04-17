#ifndef __VM_H__
#define __VM_H__

#include "vm_app_def.h"

typedef struct
{
    uint32_t magic_start;
    uint32_t id;
    vm_sys_data_t sys;
    vm_user_data_t user;
    uint32_t magic_end;
}vm_data_t;

typedef struct
{
	void *pdevice;
    uint32_t addr;
    uint32_t size;
    uint32_t access_pos;
    void* p_vm_data;
    uint32_t vm_data_size;

    uint32_t flag_data_valid : 1;
    uint32_t flag_write_defer : 1;
    uint32_t flag_initialed : 1;
    uint32_t flag_modified : 1;
}vm_obj_t;

int32_t kss_vm_init(vm_obj_t *p_vm_obj,uint32_t dev_index, void* p_vm_data,uint32_t vm_data_size,uint32_t addr, uint32_t size);
int32_t kss_vm_modified(vm_obj_t* p_vm_obj);
int32_t kss_vm_write(vm_obj_t* p_vm_obj);
int32_t kss_vm_clear(vm_obj_t* p_vm_obj);

#endif /* __VM_H__ */
