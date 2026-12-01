/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _NUBIA_TOUCHPANEL_WAKE_GESTURE_H_
#define _NUBIA_TOUCHPANEL_WAKE_GESTURE_H_

#include <linux/types.h>

struct nubia_tp_wake_gesture_ops {
	int (*get)(void *data);
	int (*set)(void *data, bool enable);
};

int nubia_tp_register_wake_gesture(const struct nubia_tp_wake_gesture_ops *ops,
				   void *data);
void nubia_tp_unregister_wake_gesture(const struct nubia_tp_wake_gesture_ops *ops);

#endif /* _NUBIA_TOUCHPANEL_WAKE_GESTURE_H_ */
