/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Darling Developers */

/*
 * Hypervisor.framework stub. Darling runs on Linux hosts without a hypervisor
 * service for guests, so every entry point reports HV_UNSUPPORTED and ignores
 * its arguments. Callers fail closed on a non-zero hv_return_t instead of
 * pretending a VM, vCPU or device exists.
 *
 * Every function has the arm64 ABI of the framework's public interface, so a
 * Darwin program linked against Hypervisor.framework loads and calls it
 * unchanged. The macOS 15 GIC v3 entry points (hv_gic_*) are not provided:
 * callers resolve them with dlsym and treat their absence as "no GIC device".
 */

#include <Hypervisor/Hypervisor.h>

hv_return_t hv_vm_create(hv_vm_config_t config)
{
	(void) config;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vm_destroy(void)
{
	return HV_UNSUPPORTED;
}

hv_return_t hv_vm_get_max_vcpu_count(uint32_t *max_vcpu_count)
{
	(void) max_vcpu_count;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vm_map(void *addr, hv_ipa_t ipa, size_t size, hv_memory_flags_t flags)
{
	(void) addr; (void) ipa; (void) size; (void) flags;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vm_unmap(hv_ipa_t ipa, size_t size)
{
	(void) ipa; (void) size;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_create(hv_vcpu_t *vcpu, hv_vcpu_exit_t **exit, hv_vcpu_config_t config)
{
	(void) vcpu; (void) exit; (void) config;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_destroy(hv_vcpu_t vcpu)
{
	(void) vcpu;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_run(hv_vcpu_t vcpu)
{
	(void) vcpu;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpus_exit(hv_vcpu_t *vcpus, uint32_t vcpu_count)
{
	(void) vcpus; (void) vcpu_count;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_get_reg(hv_vcpu_t vcpu, hv_reg_t reg, uint64_t *value)
{
	(void) vcpu; (void) reg; (void) value;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_set_reg(hv_vcpu_t vcpu, hv_reg_t reg, uint64_t value)
{
	(void) vcpu; (void) reg; (void) value;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_get_simd_fp_reg(hv_vcpu_t vcpu, hv_simd_fp_reg_t reg, hv_simd_fp_uchar16_t *value)
{
	(void) vcpu; (void) reg; (void) value;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_set_simd_fp_reg(hv_vcpu_t vcpu, hv_simd_fp_reg_t reg, hv_simd_fp_uchar16_t value)
{
	(void) vcpu; (void) reg; (void) value;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_get_sys_reg(hv_vcpu_t vcpu, hv_sys_reg_t reg, uint64_t *value)
{
	(void) vcpu; (void) reg; (void) value;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_set_sys_reg(hv_vcpu_t vcpu, hv_sys_reg_t reg, uint64_t value)
{
	(void) vcpu; (void) reg; (void) value;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_set_pending_interrupt(hv_vcpu_t vcpu, hv_interrupt_type_t type, bool pending)
{
	(void) vcpu; (void) type; (void) pending;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_get_vtimer_mask(hv_vcpu_t vcpu, bool *masked)
{
	(void) vcpu; (void) masked;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_set_vtimer_mask(hv_vcpu_t vcpu, bool masked)
{
	(void) vcpu; (void) masked;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_get_vtimer_offset(hv_vcpu_t vcpu, uint64_t *offset)
{
	(void) vcpu; (void) offset;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_set_vtimer_offset(hv_vcpu_t vcpu, uint64_t offset)
{
	(void) vcpu; (void) offset;
	return HV_UNSUPPORTED;
}

hv_return_t hv_vcpu_get_exec_time(hv_vcpu_t vcpu, uint64_t *time)
{
	(void) vcpu; (void) time;
	return HV_UNSUPPORTED;
}
