cmake_minimum_required(VERSION 2.8.3)
project(seed)

## Find catkin macros and libraries
## if COMPONENTS list like find_package(catkin REQUIRED COMPONENTS xyz)
## is used, also find other catkin packages
find_package(catkin REQUIRED COMPONENTS
  roscpp
  roslib
  rospy
  geometry_msgs
  nav_msgs
  #moveit_core
  #moveit_ros_perception
  #moveit_ros_planning_interface
  message_generation
  tf
  image_transport
  cv_bridge
  pcl_ros
)

#include openCV
find_package( OpenCV REQUIRED )

## System dependencies are found with CMake's conventions
# find_package(Boost REQUIRED COMPONENTS system)

## Uncomment this if the package has a setup.py. This macro ensures
## modules and global scripts declared therein get installed
## See http://ros.org/doc/api/catkin/html/user_guide/setup_dot_py.html
# catkin_python_setup()

################################################
## Declare ROS messages, services and actions ##
################################################

## To declare and build messages, services or actions from within this
## package, follow these steps:
## * Let MSG_DEP_SET be the set of packages whose message types you use in
##   your messages/services/actions (e.g. std_msgs, actionlib_msgs, ...).
## * In the file package.xml:
##   * add a build_depend and a run_depend tag for each package in MSG_DEP_SET
##   * If MSG_DEP_SET isn't empty the following dependencies might have been
##     pulled in transitively but can be declared for certainty nonetheless:
##     * add a build_depend tag for "message_generation"
##     * add a run_depend tag for "message_runtime"
## * In this file (CMakeLists.txt):
##   * add "message_generation" and every package in MSG_DEP_SET to
##     find_package(catkin REQUIRED COMPONENTS ...)
##   * add "message_runtime" and every package in MSG_DEP_SET to
##     catkin_package(CATKIN_DEPENDS ...)
##   * uncomment the add_*_files sections below as needed
##     and list every .msg/.srv/.action file to be processed
##   * uncomment the generate_messages entry below
##   * add every package in MSG_DEP_SET to generate_messages(DEPENDENCIES ...)

## Generate messages in the 'msg' folder
# add_message_files(
#   FILES
#   AllObject.msg
#   Object.msg
#   Result.msg
#   ResultField.msg
# )

# Generate services in the 'srv' folder
 add_service_files(
   FILES
   set_wmv.srv
   add_node.srv
   del_node.srv
   set_regulation_value.srv
   add_regulated_nodes.srv
   del_regulated_nodes.srv
 )

## Generate actions in the 'action' folder
# add_action_files(
#   FILES
#   Action1.action
#   Action2.action
# )

## Generate added messages and services with any dependencies listed here
 generate_messages(
   DEPENDENCIES
   std_msgs  # Or other packages containing msgs
 )

###################################
## catkin specific configuration ##
###################################
## The catkin_package macro generates cmake config files for your package
## Declare things to be passed to dependent projects
## INCLUDE_DIRS: uncomment this if you package contains header files
## LIBRARIES: libraries you create in this project that dependent projects also need
## CATKIN_DEPENDS: catkin_packages dependent projects also need
## DEPENDS: system dependencies of this project that dependent projects also need
catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES seed
#  CATKIN_DEPENDS other_catkin_pkg
#  DEPENDS system_lib
	CATKIN_DEPENDS message_runtime
)

###########
## Build ##
###########

# -g gives information for the sigsegv-backtrace
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -no-pie" )

#Set location of catkin workspace
#SET( CATKIN_WORKSPACE $ENV{HOME}/catkin_ws )


##---Header
#Set location of the .h files for eclipse prolog, player/stage, Open-prs and Pompd
#SET( ECLIPSE_HEADER_PATH $ENV{HOME}/devel/src/eclipseclp/include/x86_64_linux )
SET( ECLIPSE_SEED_DIR ${PROJECT_SOURCE_DIR}/eclipseclp )
SET( ECLIPSE_HEADER_PATH ${PROJECT_SOURCE_DIR}/eclipseclp/include/x86_64_linux )
#SET( OPRS_HEADER_PATH		 $ENV{ROBOTPKG_BASE}/include/openprs )
#---


##---Libraries
SET( ECLIPSE_LIB_PATH ${PROJECT_SOURCE_DIR}/eclipseclp/lib/x86_64_linux )
#---

include_directories( ${ECLIPSE_HEADER_PATH} )
include_directories( /usr/lib/swi-prolog/include )
#include_directories( ${POMDP_HEADER_PATH} )
#include_directories( ${OPRS_HEADER_PATH} )

#include_directories( ${CATKIN_WORKSPACE}/src/seed/graphviz )


include(CheckCXXCompilerFlag)
CHECK_CXX_COMPILER_FLAG("-std=c++11" COMPILER_SUPPORTS_CXX11)
CHECK_CXX_COMPILER_FLAG("-std=c++0x" COMPILER_SUPPORTS_CXX0X)
if(COMPILER_SUPPORTS_CXX11)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
elseif(COMPILER_SUPPORTS_CXX0X)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++0x")
else()
message(STATUS "The compiler ${CMAKE_CXX_COMPILER} has no C++11 support. Please use a different C++ compiler.")
endif()



## Specify additional locations of header files
## Your package locations should be listed before other locations
# include_directories(include)
include_directories(
  ${catkin_INCLUDE_DIRS}
)

## Declare a cpp library
# add_library(seed_2_0
#   src/${PROJECT_NAME}/seed_2_0.cpp
# )

## Declare a cpp executable
SET( SEED_SRC
	src/seed.cpp 
	src/WM.cpp
    	src/behaviour.cpp
	src/seed_wakeUp.cpp
	#src/LTM_eclipseclp.cpp
	src/LTM_swipl.cpp
	#gui:
	src/behaviour/GUI/gui_src/gui_tree.cpp
	#neural-network:
	src/utils/machine_learning/seed_nn.cpp
)

#add_executable(seed src/seed.cpp)

add_executable(seed 
    ${SEED_SRC})


## Add cmake target dependencies of the executable/library
## as an example, message headers may need to be generated before nodes
# add_dependencies(seed_2_0_node seed_2_0_generate_messages_cpp)

## Specify libraries to link a library or executable target against
target_link_libraries(seed ${catkin_LIBRARIES}	
	opencv_core 
	opencv_highgui
	opencv_imgproc
	opencv_features2d
	#opencv_xfeatures2d #sift
    	#$ENV{HOME}/devel/src/eclipseclp/lib/x86_64_linux/libeclipse.so
    	#${PROJECT_SOURCE_DIR}/eclipseclp/lib/x86_64_linux/libeclipse.so
    	#gmp
	/usr/lib/swi-prolog/lib/x86_64-linux/libswipl.so
	#/usr/lib/x86_64-linux-gnu/libespeak-ng.so #espeak-ng #espeak-based behaviors #NEVER USED
	espeak #simple espeak-api
    	#${PROJECT_SOURCE_DIR}/eclipseclp/lib/x86_64_linux/asdasd #libgmp.so.3.3.3
)

#find_package(Eigen REQUIRED)
#include_directories(SYSTEM ${Boost_INCLUDE_DIR} ${EIGEN_INCLUDE_DIRS})

# COMMENT/UNCOMMENT to remove/add GRAPHVIZ (show(_) behaviour)
# Use the package PkgConfig to detect GRAPHVIZ headers/library files
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED libgvc)
# Setup CMake to use GRAPHVIZ, tell the compiler where to look for headers
# and to the linker where to look for libraries
include_directories(${GTK3_INCLUDE_DIRS})
link_directories(${GTK3_LIBRARY_DIRS})
# Add other flags to the compiler
add_definitions(${GTK3_CFLAGS_OTHER})
# Link the target to the GRAPHVIZ libraries
target_link_libraries( seed ${GTK3_LIBRARIES})

# COMMENT/UNCOMMENT to remove/add Qt5 (gui() behaviour)
# Use the package PkgConfig to detect Qt5 headers/library files
find_package(Qt5Widgets CONFIG REQUIRED)
# Link the target to the Qt5 libraries
target_link_libraries(seed Qt5::Widgets)

find_package(Qt5Charts CONFIG REQUIRED)
target_link_libraries(seed Qt5::Charts)





#############
## Install ##
#############

# all install targets should use catkin DESTINATION variables
# See http://ros.org/doc/api/catkin/html/adv_user_guide/variables.html

## Mark executable scripts (Python etc.) for installation
## in contrast to setup.py, you can choose the destination
# install(PROGRAMS
#   scripts/my_python_script
#   DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
# )

## Mark executables and/or libraries for installation
# install(TARGETS seed seed_node
#   ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
#   LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
#   RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
# )

## Mark cpp header files for installation
# install(DIRECTORY include/${PROJECT_NAME}/
#   DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
#   FILES_MATCHING PATTERN "*.h"
#   PATTERN ".svn" EXCLUDE
# )

## Mark other files for installation (e.g. launch and bag files, etc.)
# install(FILES
#   # myfile1
#   # myfile2
#   DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
# )

#############
## Testing ##
#############

## Add gtest based cpp test target and link libraries
# catkin_add_gtest(${PROJECT_NAME}-test test/test_seed.cpp)
# if(TARGET ${PROJECT_NAME}-test)
#   target_link_libraries(${PROJECT_NAME}-test ${PROJECT_NAME})
# endif()

## Add folders to be run by python nosetests
# catkin_add_nosetests(test)
