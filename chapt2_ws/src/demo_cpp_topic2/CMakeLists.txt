cmake_minimum_required(VERSION 3.8)
project(demo_cpp_topic2)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(OpenSSL REQUIRED)
include_directories(include)

add_executable(novel_pub_node src/novel_pub_node.cpp)
add_executable(novel_sub_node src/novel_sub_node.cpp)
target_link_libraries(novel_sub_node espeak-ng)
ament_target_dependencies(novel_pub_node rclcpp example_interfaces)
ament_target_dependencies(novel_sub_node rclcpp example_interfaces)


target_link_libraries(novel_pub_node
  OpenSSL::SSL
  OpenSSL::Crypto
)

target_compile_definitions(novel_pub_node PRIVATE CPPHTTPLIB_OPENSSL_SUPPORT)
target_compile_options(novel_pub_node PRIVATE -Wno-deprecated-declarations)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

install(TARGETS novel_pub_node novel_sub_node
  DESTINATION lib/${PROJECT_NAME}
)
ament_package()
