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


# References

Main reference.
```
@article{caccavale2022robotic,
  title={A robotic cognitive control framework for collaborative task execution and learning},
  author={Caccavale, Riccardo and Finzi, Alberto},
  journal={Topics in Cognitive Science},
  volume={14},
  number={2},
  pages={327--343},
  year={2022},
  publisher={Wiley Online Library}                                                                            
}
```

See also.
```
@article{cacace2023combining,
  title={Combining human guidance and structured task execution during physical human--robot collaboration},
  author={Cacace, Jonathan and Caccavale, Riccardo and Finzi, Alberto and Grieco, Riccardo},
  journal={Journal of Intelligent Manufacturing},
  volume={34},
  number={7},
  pages={3053--3067},
  year={2023},
  publisher={Springer}
}

@article{caccavale2019kinesthetic,
  title={Kinesthetic teaching and attentional supervision of structured tasks in human--robot interaction},
  author={Caccavale, Riccardo and Saveriano, Matteo and Finzi, Alberto and Lee, Dongheui},
  journal={Autonomous Robots},
  volume={43},
  pages={1291--1307},
  year={2019},
  publisher={Springer}
}
```

# Acknowledgments
This repository has been developed with funding from the European Union under the Horizon Europe (HE) Framework Programme through the following projects:
- Inverse – Grant Agreement No. 101136067
- euROBIN – Grant Agreement No. 101070596

Views and opinions expressed are however those of the author(s) only and do not necessarily reflect those of the European Union or the European Health and Digital Executive Agency (HADEA). Neither the European Union nor HADEA can be held responsible for them.

# License
This project is licensed under the MIT License.
You are free to use, modify, and distribute this software with proper attribution. See the [LICENSE](src/seed/LICENSE) file for details.