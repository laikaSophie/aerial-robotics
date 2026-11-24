cmake_minimum_required(VERSION 3.16)
project(WindVelocityPublisher)

find_package(gz-sim8 REQUIRED)
find_package(gz-transport13 REQUIRED)
find_package(gz-msgs10 REQUIRED)
find_package(gz-plugin2 REQUIRED COMPONENTS register)

add_library(WindVelocityPublisher SHARED
    WindVelocityPublisher.cc
)

target_compile_features(WindVelocityPublisher PRIVATE cxx_std_17)

target_link_libraries(WindVelocityPublisher PRIVATE
    gz-sim8::gz-sim8
    gz-transport13::gz-transport13
    gz-msgs10::gz-msgs10
    gz-plugin2::gz-plugin2
)

install(TARGETS WindVelocityPublisher
    LIBRARY DESTINATION lib
)
