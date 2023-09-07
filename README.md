# SEED
version 6.0 (ROS2 version)

## SEED instructions
empty

### Installation
The whole SEED architecture is wrapped into a ROS2 node, please ensure that a working ROS2 version is installed.

In order to build the SEED package the following additional dependancies must be installed:
```
sudo apt install swi-prolog
sudo apt install libgraphviz-dev
sudo apt install libqt5charts5-dev
sudo apt install libespeak-dev
```
In case of problems with the swi-prolog package pleas refer to the offical [website](https://www.swi-prolog.org/)

NOTE: you could need to add /usr/lib/swi-prolog/lib/<ARCH>/ to your LD_LIBRARY_PATH in order to find libswipl.so

### Execution
To execute SEED simply type the following command while a roscore is on:
```
ros2 run seed seed
```
then several default nodes should be loaded and expanded in the SEED working menmory.

To check the list of loaded nodes you can type the `listing` command into the shell.

To start the QT5 GUI you can type `gui` into the shell.

### Implementation
The SEED architecture is based on a hierarchical decomposition of tasks that can be either abstract (collectors for subtasks) or concrete (actual code). The hierarchical tasks are represented as prolog schemas collected into LTM files in the LTM/ folder. Different LTM files can be used to specify the set of tasks in the behavioral repository of the system. Default file is seed_LTM.prolog, in order to specify a different file you can run the SEED node as follows
```
ros2 run seed seed [NAME]
```
The variable [NAME] is used to identify this SEED instance, it automatically load a seed_[NAME]_LTM.prolog file from the LTM/ folder as the repository for that SEED instance.

The nodes that are loaded by default are specified into the "alive" schema.

In order to create a new abstract node you can just add a new schema into the LTM and compose it with other schemata if needed.

In order to create a new concrete node, a new cpp class must be created by implementing the virtual Behaviour class. The file countaining the class must be included into the seed_wakeUp.cpp file and the class must be added into the specified list of behaviors (new if entry).
