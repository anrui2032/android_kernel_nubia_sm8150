/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _NUBIA_FP_VENDOR_H_
#define _NUBIA_FP_VENDOR_H_

#include <linux/of.h>
#include <linux/slab.h>
#include <linux/string.h>

static inline void report_fp_vendor(const char *vendor)
{
	struct device_node *np = of_find_node_by_path("/firmware/android");
	struct property *prop;

	if (!np)
		return;

	prop = kzalloc(sizeof(*prop), GFP_KERNEL);
	if (prop) {
		prop->name = "fingerprint.id";
		prop->value = (void *)vendor;
		prop->length = strlen(vendor);
		if (of_add_property(np, prop))
			kfree(prop);
	}

	of_node_put(np);
}

#endif /* _NUBIA_FP_VENDOR_H_ */
