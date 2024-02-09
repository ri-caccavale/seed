# SEED
version 7.1 (ROS2 version + Docker)

## SEED instructions
empty

### Installation
The whole SEED architecture is wrapped into a ROS2 node, please ensure that a working ROS2 version is installed.

In order to build the SEED package the following additional dependancies must be installed:
```
# standard SEED dependancies
sudo apt install swi-prolog
sudo apt install libgraphviz-dev
sudo apt install libqt5charts5-dev
sudo apt install libespeak-dev
```
In case of problems with the swi-prolog package pleas refer to the offical [website](https://www.swi-prolog.org/)

### Execution
To execute SEED simply type the following command while a roscore is on:
```
ros2 run seed_pdt seed
```
then several default nodes should be loaded and expanded in the SEED working menmory.

To check the list of loaded nodes you can type the `listing` command into the shell.

To start the QT5 GUI you can type `gui` into the shell.

### Implementation
The SEED architecture is based on a hierarchical decomposition of tasks that can be either abstract (collectors for subtasks) or concrete (actual code). The hierarchical tasks are represented as prolog schemas collected into LTM files in the LTM/ folder. Different LTM files can be used to specify the set of tasks in the behavioral repository of the system. Default file is seed_LTM.prolog, in order to specify a different file you can run the SEED node as follows
```
ros2 run seed_pdt seed [NAME]
```
The variable [NAME] is used to identify this SEED instance, it automatically load a seed_[NAME]_LTM.prolog file from the LTM/ folder as the repository for that SEED instance.

The nodes that are loaded by default are specified into the "alive" schema.

In order to create a new abstract node you can just add a new schema into the LTM and compose it with other schemata if needed.

In order to create a new concrete node, a new cpp class must be created by implementing the virtual Behavior class. The file countaining the class must be included into the seed_wakeUp.cpp file and the class must be added into the specified list of behaviors (new if entry).

## SEED and Prsima-Drone-Team (PDT) instructions

In the PDT domain, there are two instances of SEED to be called: one for the rover and another for the drone. Both will have their dedicated GUI and task representation. In order to run the, open two terminals:
- in Terminal1 (drone-side) run the command:
```
ros2 run seed_pdt seed pdt_drone
```
- in Terminal2 (rover-side) run the command:
```
ros2 run seed_pdt seed pdt_rover
```
In both cases the GUI should open automatically and the agents should start with the assigned tasks. The output of SEED is published as a string message on the topic /seed_pdt_[AGENT]/command where [AGENT] can be drone or rover.

The input of the system is mainly provided by observing the TF. A tfobserver behavior implements a rule-based system to retrieve regulations and state variables from TF. Rules are specified in the .rules files inside the observer/ direcroty.
