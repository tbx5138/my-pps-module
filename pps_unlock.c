#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kprobes.h>
#include <linux/ptrace.h>

MODULE_LICENSE("GPL");

static struct kprobe kp_tcpm_select = {
    .symbol_name = "tcpm_pd_select_pps_apdo", 
};

static int handler_pre(struct kprobe *p, struct pt_regs *regs) {
    pr_info("PPS_HACK: Intercepted tcpm_pd_select_pps_apdo!\n");
    return 0; 
}

static int __init pps_hack_init(void) {
    int ret;
    kp_tcpm_select.pre_handler = handler_pre;
    ret = register_kprobe(&kp_tcpm_select);
    if (ret < 0) {
        pr_err("PPS_HACK: register_kprobe failed, returned %d\n", ret);
        return ret;
    }
    pr_info("PPS_HACK: Planted kprobe at %p\n", kp_tcpm_select.addr);
    return 0;
}

static void __exit pps_hack_exit(void) {
    unregister_kprobe(&kp_tcpm_select);
    pr_info("PPS_HACK: kprobe removed\n");
}

module_init(pps_hack_init);
module_exit(pps_hack_exit);
