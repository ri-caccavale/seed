# Introduction
This is a dockerized version of the SEED (Supervisory system for Emphasis-based Executive Decision-making) framework, including seed and seed_gui packages.

# Instructions
Here instructions to build and use the package.

## Installation and Build
This package works in ROS2 and makes use of dockerfile for the installation.

In order to build the package run the following command form the local folder:
```
# standard SEED dependancies
./docker_build.sh seed_img
```

NOTE: if changes are made to the files inside the src directory, the package has to be built again. 

## Execution

To run SEED, enter the following commands:
```
./docker_run.sh seed_img seed_cnt
ros2 run seed seed test
```

To open the GUI, in a new terminal, enter the following commands:
```
./docker_attach.sh seed_cnt
ros2 run seed_gui seed_gui test
```

## Further Instructions

For additional instructions on the specific seed and seed_gui packages please refer to the specific README files:

[SEED Guide](src/seed/README.md)

[SEED_GUI Guide](src/seed_gui/README.md)
