// SPDX-License-Identifier: GPL-2.0
#include <linux/errno.h>
#include <linux/export.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/mutex.h>
#include <linux/sysfs.h>

#include "touchpanel_wake_gesture.h"

static DEFINE_MUTEX(wake_gesture_lock);
static struct kobject *tp_kobj;
static const struct nubia_tp_wake_gesture_ops *active_ops;
static void *active_data;

static ssize_t double_tap_show(struct kobject *kobj,
			       struct kobj_attribute *attr, char *buf)
{
	int ret = -ENODEV;

	mutex_lock(&wake_gesture_lock);
	if (active_ops && active_ops->get)
		ret = active_ops->get(active_data);
	mutex_unlock(&wake_gesture_lock);

	if (ret < 0)
		return ret;

	return scnprintf(buf, PAGE_SIZE, "%d\n", ret ? 1 : 0);
}

static ssize_t double_tap_store(struct kobject *kobj,
				struct kobj_attribute *attr,
				const char *buf, size_t count)
{
	bool enable;
	int ret;

	ret = kstrtobool(buf, &enable);
	if (ret)
		return ret;

	mutex_lock(&wake_gesture_lock);
	if (active_ops && active_ops->set)
		ret = active_ops->set(active_data, enable);
	else
		ret = -ENODEV;
	mutex_unlock(&wake_gesture_lock);

	return ret ? ret : count;
}

static struct kobj_attribute double_tap_attr = __ATTR_RW(double_tap);

int nubia_tp_register_wake_gesture(const struct nubia_tp_wake_gesture_ops *ops,
				   void *data)
{
	struct kobject *kobj;
	int ret;

	if (!ops || !ops->get || !ops->set)
		return -EINVAL;

	mutex_lock(&wake_gesture_lock);
	if (active_ops) {
		mutex_unlock(&wake_gesture_lock);
		return -EBUSY;
	}

	if (!tp_kobj) {
		tp_kobj = kobject_create_and_add("touchpanel", NULL);
		if (!tp_kobj) {
			mutex_unlock(&wake_gesture_lock);
			return -ENOMEM;
		}
	}

	active_ops = ops;
	active_data = data;
	kobj = tp_kobj;
	mutex_unlock(&wake_gesture_lock);

	ret = sysfs_create_file(kobj, &double_tap_attr.attr);
	if (ret) {
		mutex_lock(&wake_gesture_lock);
		if (active_ops == ops) {
			active_ops = NULL;
			active_data = NULL;
		}
		mutex_unlock(&wake_gesture_lock);
	}

	return ret;
}
EXPORT_SYMBOL_GPL(nubia_tp_register_wake_gesture);

void nubia_tp_unregister_wake_gesture(const struct nubia_tp_wake_gesture_ops *ops)
{
	struct kobject *kobj = NULL;

	mutex_lock(&wake_gesture_lock);
	if (active_ops == ops) {
		active_ops = NULL;
		active_data = NULL;
		kobj = tp_kobj;
	}
	mutex_unlock(&wake_gesture_lock);

	if (kobj)
		sysfs_remove_file(kobj, &double_tap_attr.attr);
}
EXPORT_SYMBOL_GPL(nubia_tp_unregister_wake_gesture);
