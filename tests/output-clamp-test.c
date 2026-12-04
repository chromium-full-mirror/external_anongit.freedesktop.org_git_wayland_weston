/*
 * Copyright 2026 Kerem Söke
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice (including the
 * next paragraph) shall be included in all copies or substantial
 * portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT.  IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "config.h"

#include <libweston/libweston.h>
#include "libweston-internal.h"
#include "weston-test-runner.h"
#include "weston-test-fixture-compositor.h"
#include "weston-test-assert.h"

static enum test_result_code
fixture_setup(struct weston_test_harness *harness)
{
	struct compositor_setup setup;

	compositor_setup_defaults(&setup);
	setup.shell = SHELL_TEST_DESKTOP;

	return weston_test_harness_execute_as_plugin(harness, &setup);
}
DECLARE_FIXTURE_SETUP(fixture_setup);

static struct weston_coord_global
at(double x, double y)
{
	struct weston_coord_global pos;

	pos.c = weston_coord(x, y);
	return pos;
}

static enum test_result_code
output_contains_fractions(struct wet_testsuite_data *suite_data,
			  struct weston_compositor *compositor)
{
	struct weston_output *output;
	double x, y, w, h;

	output = wl_container_of(compositor->output_list.next, output, link);
	x = output->pos.c.x;
	y = output->pos.c.y;
	w = output->width;
	h = output->height;

	test_assert_true(weston_output_contains_coord(output, at(x, y)));
	test_assert_true(weston_output_contains_coord(output,
						      at(x + w - 0.5,
							 y + h - 0.5)));
	test_assert_false(weston_output_contains_coord(output,
						       at(x - 0.4, y + 10)));
	test_assert_false(weston_output_contains_coord(output,
						       at(x + 10, y - 0.4)));
	test_assert_false(weston_output_contains_coord(output,
						       at(x + w, y + 10)));
	test_assert_false(weston_output_contains_coord(output,
						       at(x + 10, y + h)));

	return RESULT_OK;
}

static enum test_result_code
output_clamp_fractions(struct wet_testsuite_data *suite_data,
		       struct weston_compositor *compositor)
{
	struct weston_output *output;
	struct weston_coord_global pos;
	double x, y, w, h;

	output = wl_container_of(compositor->output_list.next, output, link);
	x = output->pos.c.x;
	y = output->pos.c.y;
	w = output->width;
	h = output->height;

	pos = weston_coord_global_clamp_for_output(at(x - 0.4, y - 0.4),
						   output);
	test_assert_f64_eq(pos.c.x, x);
	test_assert_f64_eq(pos.c.y, y);

	pos = weston_coord_global_clamp_for_output(at(x + 10.5, y + 20.25),
						   output);
	test_assert_f64_eq(pos.c.x, x + 10.5);
	test_assert_f64_eq(pos.c.y, y + 20.25);

	/* A client gets the position as wl_fixed: it must stay below the
	 * size of a surface that ends at the output's edge. */
	pos = weston_coord_global_clamp_for_output(at(x + w + 5, y + h + 5),
						   output);
	test_assert_true(weston_output_contains_coord(output, pos));
	test_assert_s32_lt(wl_fixed_from_double(pos.c.x - x),
			   wl_fixed_from_double(w));
	test_assert_s32_lt(wl_fixed_from_double(pos.c.y - y),
			   wl_fixed_from_double(h));
	test_assert_f64_gt(pos.c.x, x + w - 1);
	test_assert_f64_gt(pos.c.y, y + h - 1);

	return RESULT_OK;
}

DECLARE_TEST_LIST(
	TESTFN_PLUGIN(output_contains_fractions),
	TESTFN_PLUGIN(output_clamp_fractions),
);
