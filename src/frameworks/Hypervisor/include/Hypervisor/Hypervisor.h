/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Darling Developers */

/*
 * Hypervisor.framework for Darling.
 *
 * Darling has no hypervisor service for guests, so every entry point of
 * this framework reports HV_UNSUPPORTED and changes no state. Callers
 * check hv_return_t and fail closed, as they do on a Mac whose host does
 * not support hardware virtualization.
 *
 * The declarations cover the arm64 C interface that Darwin programs link
 * against. hv_return_t, hv_vcpu_t, the register types and the return codes
 * are the framework's public ABI; hv_vm_config_t and hv_vcpu_config_t are
 * opaque pointer-sized handles.
 */

#ifndef _HYPERVISOR_H_
#define _HYPERVISOR_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t hv_return_t;

#define HV_SUCCESS ((hv_return_t) 0)
#define HV_ERROR ((hv_return_t) 0xfae94001u)
#define HV_BUSY ((hv_return_t) 0xfae94002u)
#define HV_BAD_ARGUMENT ((hv_return_t) 0xfae94003u)
#define HV_ILLEGAL_GUEST_STATE ((hv_return_t) 0xfae94004u)
#define HV_NO_RESOURCES ((hv_return_t) 0xfae94005u)
#define HV_NO_DEVICE ((hv_return_t) 0xfae94006u)
#define HV_DENIED ((hv_return_t) 0xfae94007u)
#define HV_EXISTS ((hv_return_t) 0xfae94008u)
#define HV_UNSUPPORTED ((hv_return_t) 0xfae9400fu)

#define HV_MEMORY_READ ((hv_memory_flags_t) (1u << 0))
#define HV_MEMORY_WRITE ((hv_memory_flags_t) (1u << 1))
#define HV_MEMORY_EXEC ((hv_memory_flags_t) (1u << 2))

typedef uint64_t hv_vcpu_t;
typedef uint64_t hv_ipa_t;
typedef uint64_t hv_memory_flags_t;
typedef uint32_t hv_reg_t;
typedef uint32_t hv_simd_fp_reg_t;
typedef uint16_t hv_sys_reg_t;
typedef uint32_t hv_interrupt_type_t;

typedef void *hv_vm_config_t;
typedef void *hv_vcpu_config_t;
typedef struct hv_vcpu_exit hv_vcpu_exit_t;

/* The 128-bit SIMD/FP register value: passed in a vector register on arm64. */
typedef unsigned char hv_simd_fp_uchar16_t __attribute__((vector_size(16)));

#define HV_INTERRUPT_TYPE_IRQ ((hv_interrupt_type_t) 0)
#define HV_INTERRUPT_TYPE_FIQ ((hv_interrupt_type_t) 1)

#define HV_EXPORT __attribute__((visibility("default")))

HV_EXPORT hv_return_t hv_vm_create(hv_vm_config_t config);
HV_EXPORT hv_return_t hv_vm_destroy(void);
HV_EXPORT hv_return_t hv_vm_get_max_vcpu_count(uint32_t *max_vcpu_count);
HV_EXPORT hv_return_t hv_vm_map(void *addr, hv_ipa_t ipa, size_t size, hv_memory_flags_t flags);
HV_EXPORT hv_return_t hv_vm_unmap(hv_ipa_t ipa, size_t size);

HV_EXPORT hv_return_t hv_vcpu_create(hv_vcpu_t *vcpu, hv_vcpu_exit_t **exit, hv_vcpu_config_t config);
HV_EXPORT hv_return_t hv_vcpu_destroy(hv_vcpu_t vcpu);
HV_EXPORT hv_return_t hv_vcpu_run(hv_vcpu_t vcpu);
HV_EXPORT hv_return_t hv_vcpus_exit(hv_vcpu_t *vcpus, uint32_t vcpu_count);

HV_EXPORT hv_return_t hv_vcpu_get_reg(hv_vcpu_t vcpu, hv_reg_t reg, uint64_t *value);
HV_EXPORT hv_return_t hv_vcpu_set_reg(hv_vcpu_t vcpu, hv_reg_t reg, uint64_t value);
HV_EXPORT hv_return_t hv_vcpu_get_simd_fp_reg(hv_vcpu_t vcpu, hv_simd_fp_reg_t reg,
	hv_simd_fp_uchar16_t *value);
HV_EXPORT hv_return_t hv_vcpu_set_simd_fp_reg(hv_vcpu_t vcpu, hv_simd_fp_reg_t reg,
	hv_simd_fp_uchar16_t value);
HV_EXPORT hv_return_t hv_vcpu_get_sys_reg(hv_vcpu_t vcpu, hv_sys_reg_t reg, uint64_t *value);
HV_EXPORT hv_return_t hv_vcpu_set_sys_reg(hv_vcpu_t vcpu, hv_sys_reg_t reg, uint64_t value);

HV_EXPORT hv_return_t hv_vcpu_set_pending_interrupt(hv_vcpu_t vcpu, hv_interrupt_type_t type,
	bool pending);
HV_EXPORT hv_return_t hv_vcpu_get_vtimer_mask(hv_vcpu_t vcpu, bool *masked);
HV_EXPORT hv_return_t hv_vcpu_set_vtimer_mask(hv_vcpu_t vcpu, bool masked);
HV_EXPORT hv_return_t hv_vcpu_get_vtimer_offset(hv_vcpu_t vcpu, uint64_t *offset);
HV_EXPORT hv_return_t hv_vcpu_set_vtimer_offset(hv_vcpu_t vcpu, uint64_t offset);
HV_EXPORT hv_return_t hv_vcpu_get_exec_time(hv_vcpu_t vcpu, uint64_t *time);

#ifdef __cplusplus
}
#endif

#endif
