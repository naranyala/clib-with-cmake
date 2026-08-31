clib_add_test(test_math     test_math.c)
clib_add_test(test_strings  test_strings.c)
clib_add_test(test_container test_container.c)

if(CLIB_ENABLE_LOG)
    clib_add_test(test_log test_log.c)
endif()

if(CLIB_ENABLE_JSON)
    clib_add_test(test_json test_json.c)
endif()
