#include "sbi.h"

long sbi_get_spec_version(void)
{
    return sbi_call(SBI_EXT_BASE, SBI_FID_GET_SPEC_VER, 0, 0).value;
}

long sbi_get_impl_id(void)
{
    return sbi_call(SBI_EXT_BASE, SBI_FID_GET_IMPL_ID, 0, 0).value;
}

void sbi_shutdown(void)
{
    sbi_call(SBI_EXT_SRST, SBI_FID_SRST_RESET,
             SBI_SRST_SHUTDOWN, SBI_SRST_REASON_NONE);
}

void sbi_reboot(void)
{
    sbi_call(SBI_EXT_SRST, SBI_FID_SRST_RESET,
             SBI_SRST_COLD_REBOOT, SBI_SRST_REASON_NONE);
}

void sbi_set_timer(unsigned long stime_value)
{
    sbi_call(SBI_EXT_TIME, SBI_FID_SET_TIMER, (long)stime_value, 0);
}
