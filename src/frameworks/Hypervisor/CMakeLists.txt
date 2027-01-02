project(Hypervisor)

remove_sdk_framework(Hypervisor)

set(DYLIB_COMPAT_VERSION "1.0.0")
set(DYLIB_CURRENT_VERSION "1.0.0")

set(FRAMEWORK_VERSION "A")

generate_sdk_framework(Hypervisor
	VERSION ${FRAMEWORK_VERSION}
	HEADER "include/Hypervisor"
)

add_framework(Hypervisor
	FAT
	CURRENT_VERSION
	VERSION ${FRAMEWORK_VERSION}

	SOURCES
		src/Hypervisor.c

	DEPENDENCIES
		system
)
