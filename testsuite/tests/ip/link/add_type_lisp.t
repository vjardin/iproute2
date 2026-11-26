#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-or-later
# Copyright (c) 2026 Vincent Jardin <vjardin@free.fr>, Free Mobile

. lib/generic.sh

# Skip test on a kernel without LISP
NEW_DEV="$(rand_dev)"
$IP link add dev "$NEW_DEV" type lisp id 1 2> /dev/null || ts_skip
$IP link del dev "$NEW_DEV"

ts_log "[Testing Add LISP interface (instance ID)]"
NEW_DEV="$(rand_dev)"

ts_ip "$0" "Add $NEW_DEV LISP interface (instance ID)" link add dev "$NEW_DEV" type lisp id 101

ts_ip "$0" "Show $NEW_DEV LISP interface (instance ID)" -d link show dev "$NEW_DEV"
test_on "$NEW_DEV"
test_on "lisp id 101"
test_on_not "external"
test_on_not "local"

ts_ip "$0" "Del $NEW_DEV LISP interface (instance ID)" link del dev "$NEW_DEV"


ts_log "[Testing Add LISP interface (local RLOCs)]"
NEW_DEV="$(rand_dev)"

ts_ip "$0" "Add $NEW_DEV LISP interface (local RLOCs)" link add dev "$NEW_DEV" type lisp id 16777215 local 192.0.2.1 local 2001:db8::1

ts_ip "$0" "Show $NEW_DEV LISP interface (local RLOCs)" -d link show dev "$NEW_DEV"
test_on "$NEW_DEV"
test_on "lisp id 16777215"
test_on "local 192.0.2.1"
test_on "local 2001:db8::1"

ts_ip "$0" "Show $NEW_DEV LISP interface (local RLOCs, JSON)" -d -j link show dev "$NEW_DEV"
test_on '"id":16777215'
test_on '"local":"192.0.2.1"'
test_on '"local6":"2001:db8::1"'

ts_ip "$0" "Del $NEW_DEV LISP interface (local RLOCs)" link del dev "$NEW_DEV"


ts_log "[Testing Add LISP interface (metadata)]"
NEW_DEV="$(rand_dev)"

ts_ip "$0" "Add $NEW_DEV LISP interface (metadata)" link add dev "$NEW_DEV" type lisp external

ts_ip "$0" "Show $NEW_DEV LISP interface (metadata)" -d link show dev "$NEW_DEV"
test_on "$NEW_DEV"
test_on "lisp external"
test_on_not "lisp id"

ts_ip "$0" "Show $NEW_DEV LISP interface (metadata, JSON)" -d -j link show dev "$NEW_DEV"
test_on '"external":true'

ts_ip "$0" "Del $NEW_DEV LISP interface (metadata)" link del dev "$NEW_DEV"

