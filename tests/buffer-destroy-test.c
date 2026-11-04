/*
 * Copyright © 2026 Collabora, Ltd.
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

#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

#include "weston-test-client-helper.h"
#include "weston-test-fixture-compositor.h"
#include "weston-test-assert.h"

struct setup_args {
	struct fixture_metadata meta;
	enum weston_renderer_type renderer;
};

static const struct setup_args my_setup_args[] = {
	{
		.renderer = WESTON_RENDERER_PIXMAN,
		.meta.name = "Pixman",
	},
	{
		.renderer = WESTON_RENDERER_GL,
		.meta.name = "GL",
	},
	{
		.renderer = WESTON_RENDERER_VULKAN,
		.meta.name = "Vulkan",
	},
};

static enum test_result_code
fixture_setup(struct weston_test_harness *harness, const struct setup_args *arg)
{
	struct compositor_setup setup;

	compositor_setup_defaults(&setup);
	setup.renderer = arg->renderer;
	setup.width = 324;
	setup.height = 240;
	setup.scale = 1;
	setup.shell = SHELL_TEST_DESKTOP;

	return weston_test_harness_execute_as_client(harness, &setup);
}
DECLARE_FIXTURE_SETUP_WITH_ARG(fixture_setup, my_setup_args, meta);

static enum test_result_code
buffer_use_destroyed(struct wet_testsuite_data *suite_data)
{
	struct client *client;
	bool match;
	pixman_color_t green;
	struct buffer *buf_one, *buf_two;

	color_rgb888(&green, 0, 255, 0);

	client = create_client();
	client->surface = create_test_surface(client);
	client->surface->width = 10000; /* used only for damage */
	client->surface->height = 10000;

	buf_one = create_shm_buffer_solid(client, 100, 100, &green);
	buf_two = client_buffer_from_image_file(client, "basic-test-card", 1);

	client->surface->buffer = buf_one;

	move_client(client, 19, 19);
	client->surface->buffer = NULL;

	wl_surface_attach(client->surface->wl_surface, buf_two->proxy, 0, 0);
	wl_surface_damage(client->surface->wl_surface, 0, 0, 10000, 10000);
	/* The spec claims we can do this, as long as we don't mutate
	 * the storage.
	 */
	wl_buffer_destroy(buf_two->buf->wl_buffer);
	buf_two->buf->wl_buffer = NULL;
	wl_surface_commit(client->surface->wl_surface);

	struct verify_image_target vit = {
		.ref.basename = "buffer-destroy",
	};
	match = verify_screen_content(client, &vit, 0);
	test_assert_true(match);

	buffer_destroy(buf_one);
	buffer_destroy(buf_two);

	client_destroy(client);

	return RESULT_OK;
}

DECLARE_TEST_LIST(
	TESTFN(buffer_use_destroyed),
);
