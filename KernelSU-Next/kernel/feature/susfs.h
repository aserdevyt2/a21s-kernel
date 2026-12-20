#ifndef __KSU_FEATURE_SUSFS_H
#define __KSU_FEATURE_SUSFS_H

#include <linux/types.h>
#include <linux/cred.h>

#ifdef CONFIG_KSU_SUSFS

int ksu_handle_prctl(int option, unsigned long arg2, unsigned long arg3,
		     unsigned long arg4, unsigned long arg5);

int ksu_handle_susfs_sys_reboot(int magic1, int magic2, unsigned int cmd,
				void __user **arg);

void susfs_on_post_fs_data(void);

#ifdef CONFIG_KSU_SUSFS_SUS_MOUNT
void ksu_try_umount(const char *mnt, bool check_mnt, int flags, uid_t uid);
#endif

#ifdef CONFIG_KSU_SUSFS_TRY_UMOUNT
void susfs_try_umount_all(uid_t uid);
#endif

#endif /* CONFIG_KSU_SUSFS */

#endif /* __KSU_FEATURE_SUSFS_H */
