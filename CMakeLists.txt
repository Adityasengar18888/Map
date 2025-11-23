cmake_minimum_required(VERSION 3.10)
project(drogon_web)
set(CMAKE_CXX_STANDARD 17)
find_package(Drogon REQUIRED)
add_executable(drogon_web src/main.cc)
target_link_libraries(drogon_web PRIVATE Drogon::Drogon)

install(TARGETS drogon_web RUNTIME DESTINATION bin)
install(DIRECTORY src/controllers DESTINATION include)
install(DIRECTORY src/models DESTINATION include)
install(DIRECTORY src/views DESTINATION include)
install(DIRECTORY public DESTINATION share/drogon_web)
install(DIRECTORY config DESTINATION share/drogon_web)
install(DIRECTORY resources DESTINATION share/drogon_web)
install(DIRECTORY views DESTINATION share/drogon_web)
install(DIRECTORY logs DESTINATION share/drogon_web)
install(DIRECTORY certs DESTINATION share/drogon_web)
install(DIRECTORY plugins DESTINATION share/drogon_web)
install(DIRECTORY filters DESTINATION share/drogon_web)
install(DIRECTORY www DESTINATION share/drogon_web)
install(DIRECTORY locales DESTINATION share/drogon_web)
install(DIRECTORY scripts DESTINATION share/drogon_web)
install(DIRECTORY tasks DESTINATION share/drogon_web)
install(DIRECTORY middlewares DESTINATION share/drogon_web)
install(DIRECTORY extensions DESTINATION share/drogon_web)
install(DIRECTORY static DESTINATION share/drogon_web)
install(DIRECTORY templates DESTINATION share/drogon_web)
install(DIRECTORY assets DESTINATION share/drogon_web)
install(DIRECTORY config/dev DESTINATION share/drogon_web/config/dev)
install(DIRECTORY config/prod DESTINATION share/drogon_web/config/prod)
install(DIRECTORY config/test DESTINATION share/drogon_web/config/test)
install(DIRECTORY config/common DESTINATION share/drogon_web/config/common)
install(DIRECTORY resources/images DESTINATION share/drogon_web/resources/images)
install(DIRECTORY resources/css DESTINATION share/drogon_web/resources/css)
install(DIRECTORY resources/js DESTINATION share/drogon_web/resources/js)
install(DIRECTORY resources/fonts DESTINATION share/drogon_web/resources/fonts)
install(DIRECTORY public/images DESTINATION share/drogon_web/public/images)
install(DIRECTORY public/css DESTINATION share/drogon_web/public/css)
install(DIRECTORY public/js DESTINATION share/drogon_web/public/js)
install(DIRECTORY public/fonts DESTINATION share/drogon_web/public/fonts)
install(DIRECTORY views/templates DESTINATION share/drogon_web/views/templates)
install(DIRECTORY views/partials DESTINATION share/drogon_web/views/partials)
install(DIRECTORY logs/access DESTINATION share/drogon_web/logs/access)
install(DIRECTORY logs/error DESTINATION share/drogon_web/logs/error)
install(DIRECTORY certs/ssl DESTINATION share/drogon_web/certs/ssl)
install(DIRECTORY plugins/auth DESTINATION share/drogon_web/plugins/auth)

install(DIRECTORY filters/input DESTINATION share/drogon_web/filters/input)
install(DIRECTORY filters/output DESTINATION share/drogon_web/filters/output)
install(DIRECTORY www/html DESTINATION share/drogon_web/www/html)
install(DIRECTORY www/css DESTINATION share/drogon_web/www/css)
install(DIRECTORY www/js DESTINATION share/drogon_web/www/js)
install(DIRECTORY www/images DESTINATION share/drogon_web/www/images)
install(DIRECTORY locales/en DESTINATION share/drogon_web/locales/en)
install(DIRECTORY locales/es DESTINATION share/drogon_web/locales/es)
install(DIRECTORY scripts/setup DESTINATION share/drogon_web/scripts/setup)
install(DIRECTORY scripts/deploy DESTINATION share/drogon_web/scripts/deploy)
install(DIRECTORY tasks/cleanup DESTINATION share/drogon_web/tasks/cleanup)
install(DIRECTORY tasks/backup DESTINATION share/drogon_web/tasks/backup)
install(DIRECTORY middlewares/logging DESTINATION share/drogon_web/middlewares/logging)
install(DIRECTORY middlewares/authentication DESTINATION share/drogon_web/middlewares/authentication)
install(DIRECTORY extensions/cache DESTINATION share/drogon_web/extensions/cache)
install(DIRECTORY extensions/metrics DESTINATION share/drogon_web/extensions/metrics)
install(DIRECTORY static/images DESTINATION share/drogon_web/static/images)
install(DIRECTORY static/css DESTINATION share/drogon_web/static/css)
install(DIRECTORY static/js DESTINATION share/drogon_web/static/js)
install(DIRECTORY templates/main DESTINATION share/drogon_web/templates/main)
install(DIRECTORY templates/partials DESTINATION share/drogon_web/templates/partials)

export(TARGETS drogon_web FILE drogon_webTargets.cmake)
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/drogon_webConfigVersion.cmake"
    VERSION 1.0.0
    COMPATIBILITY AnyNewerVersion
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/drogon_webConfigVersion.cmake"
    DESTINATION lib/cmake/drogon_web
)
install(EXPORT drogon_webTargets
    FILE drogon_webTargets.cmake
    NAMESPACE drogon_web::
    DESTINATION lib/cmake/drogon_web
)
install(FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/drogon_webConfig.cmake"
    DESTINATION lib/cmake/drogon_web
)
configure_file(drogon_webConfig.cmake.in
    "${CMAKE_CURRENT_SOURCE_DIR}/drogon_webConfig.cmake"
    @ONLY
)
