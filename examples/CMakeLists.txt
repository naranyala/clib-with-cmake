clib_add_example(demo_math     demo_math.c)
clib_add_example(demo_strings  demo_strings.c)
clib_add_example(demo_container demo_container.c)

if(CLIB_ENABLE_LOG)
    clib_add_example(demo_log demo_log.c)
endif()

if(CLIB_ENABLE_JSON)
    clib_add_example(demo_json demo_json.c)
endif()
