// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * iplink_lisp.c	LISP device support
 *
 * Copyright (c) 2026 Vincent Jardin <vjardin@free.fr>, Free Mobile
 *
 * Authors:	Vincent Jardin <vjardin@free.fr>
 */

#include <stdio.h>
#include <string.h>
#include <linux/if_link.h>
#include <linux/rtnetlink.h>

#include "utils.h"
#include "ip_common.h"

/* An instance ID is 24 bits wide, RFC 9300 section 5.3. */
#define LISP_IID_MAX	0xffffff

static void print_explain(FILE *f)
{
	fprintf(f,
		"Usage: ... lisp { id IID | external }\n"
		"		[ local ADDR ]...\n"
		"\n"
		"Where:	IID  := 0-16777215\n"
		"	ADDR := IPv4 or IPv6 address, at most one of each\n"
	);
}

static void explain(void)
{
	print_explain(stderr);
}

static int lisp_parse_opt(struct link_util *lu, int argc, char **argv,
			  struct nlmsghdr *n)
{
	inet_prefix local6 = {};
	inet_prefix local = {};
	bool external = false;
	bool has_id = false;
	inet_prefix addr;
	__u32 id = 0;

	while (argc > 0) {
		if (strcmp(*argv, "id") == 0) {
			NEXT_ARG();
			if (has_id)
				duparg("id", *argv);
			if (get_u32(&id, *argv, 0) || id > LISP_IID_MAX)
				invarg("invalid id", *argv);
			has_id = true;
		} else if (strcmp(*argv, "external") == 0) {
			external = true;
		} else if (strcmp(*argv, "local") == 0) {
			NEXT_ARG();
			get_addr(&addr, *argv, AF_UNSPEC);
			if (addr.family == AF_INET6) {
				if (local6.family)
					duparg2("local", *argv);
				local6 = addr;
			} else if (addr.family == AF_INET) {
				if (local.family)
					duparg2("local", *argv);
				local = addr;
			} else {
				invarg("invalid local address", *argv);
			}
		} else {
			if (strcmp(*argv, "help") != 0)
				fprintf(stderr,
					"lisp: unknown command \"%s\"?\n",
					*argv);
			explain();
			return -1;
		}
		argc--, argv++;
	}

	if (external == has_id) {
		fprintf(stderr,
			"lisp: one of \"id\" and \"external\" is required\n");
		return -1;
	}

	if (external)
		addattr(n, 1024, IFLA_LISP_COLLECT_METADATA);
	else if (has_id)
		addattr32(n, 1024, IFLA_LISP_ID, id);
	if (local.family)
		addattr_l(n, 1024, IFLA_LISP_LOCAL, local.data, local.bytelen);
	if (local6.family)
		addattr_l(n, 1024, IFLA_LISP_LOCAL6, local6.data,
			  local6.bytelen);

	return 0;
}

static void lisp_print_opt(struct link_util *lu, FILE *f, struct rtattr *tb[])
{
	if (!tb)
		return;

	if (tb[IFLA_LISP_ID])
		print_uint(PRINT_ANY, "id", "id %u ",
			   rta_getattr_u32(tb[IFLA_LISP_ID]));

	if (tb[IFLA_LISP_COLLECT_METADATA])
		print_bool(PRINT_ANY, "external", "external ", true);

	if (tb[IFLA_LISP_LOCAL]) {
		print_string(PRINT_FP, NULL, "%s", "local ");
		print_color_string(PRINT_ANY, COLOR_INET, "local", "%s ",
				   format_host_rta(AF_INET,
						   tb[IFLA_LISP_LOCAL]));
	}

	if (tb[IFLA_LISP_LOCAL6]) {
		print_string(PRINT_FP, NULL, "%s", "local ");
		print_color_string(PRINT_ANY, COLOR_INET6, "local6", "%s ",
				   format_host_rta(AF_INET6,
						   tb[IFLA_LISP_LOCAL6]));
	}
}

static void lisp_print_help(struct link_util *lu, int argc, char **argv,
			    FILE *f)
{
	print_explain(f);
}

struct link_util lisp_link_util = {
	.id		= "lisp",
	.maxattr	= IFLA_LISP_MAX,
	.parse_opt	= lisp_parse_opt,
	.print_opt	= lisp_print_opt,
	.print_help	= lisp_print_help,
};
