if not get_option('backend-wayland')
	subdir_done()
endif

config_h.set('BUILD_WAYLAND_COMPOSITOR', '1')

srcs_wlwl = [
	'wayland.c',
	presentation_time_protocol_c,
	presentation_time_server_protocol_h,
]

# We need this for dispatch_with_timeout
if dep_wayland_client.version().version_compare('< 1.24.0')
	error('wayland-backend requires wayland >= 1.24.0. Or, you can use \'-Dbackend-wayland=false\'.')
endif

dep_libdecor = dependency('libdecor-0', required: false)
if not dep_libdecor.found()
	error('wayland-backend requires libdecor-0 which was not found. Or, you can use \'-Dbackend-wayland=false\'.')
endif

deps_wlwl = [
	dependency('wayland-client'),
	dependency('libdecor-0'),
	dep_pixman,
	dep_libweston_private,
	dep_libdrm_headers,
	dep_libshared,
	dep_libdecor,
]

if get_option('renderer-gl')
	d = dependency('wayland-egl', required: false)
	if not d.found()
		error('wayland-backend + gl-renderer requires wayland-egl which was not found. Or, you can use \'-Dbackend-wayland=false\' or \'-Drenderer-gl=false\'.')
	endif
	deps_wlwl += d
	deps_wlwl += dep_egl # for gl-renderer.h
endif

if get_option('renderer-vulkan')
	deps_wlwl += dep_vulkan # for vulkan-renderer.h
endif

plugin_wlwl = shared_library(
	'wayland-backend',
	srcs_wlwl,
	include_directories: common_inc,
	dependencies: deps_wlwl,
	name_prefix: '',
	install: true,
	install_dir: dir_module_libweston
)
env_modmap += 'wayland-backend.so=@0@;'.format(plugin_wlwl.full_path())
install_headers(backend_wayland_h, subdir: dir_include_libweston_install)
