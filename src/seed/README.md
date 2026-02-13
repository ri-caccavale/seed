# SEED (Supervisory system for Emphasis-based Executive Decision-making)
Version 8.0 (ROS2 version + Docker)

This is a dockerized version of a ROS2 node implementing the SEED functionalities. 

## About SEED
SEED is an **attentional executive system** for robotics capable of real-time orchestrating and monitoring structured robotic tasks at different levels of abstraction. It is based on the following principles:
- **Plan-oriented task representations**: composite robotic tasks are represented in a Hierarchical Task Network (HTN)-like form, and stored into a long-term repository. Multiple hierarchical tasks can be invoked at any time and evaluated for the actual execution.
- **Robot-oriented operators**: hierarhcical tasks may include one or more operators (robot processes) that need to be executed to accomplish the activity. Such operators are  plugins or behaviors in the form of C++ classes. Users can easily add custom plugins to be integrated into the system.   
- **Symbolic constraints**: Invoked tasks are associated with sybolic pre- and post-conditions at different levels of abstraction, which are continuously evaluated, and allow subtask to be rapidly enabled or disabled depending on the context.
- **Competition**: Tasks and operators can be associated to user-defined attentional regulations (emphasis) which are used by the system to schedule activities when multiple conflicting operators are enabled at the same time. 

## Working principles
The system is basically composed of 3 modules:
1. Long-Term Memory (**LTM**): is a rocedural memory where hierarchical representation of all the available tasks are stored.
2. Working Memory (**WM**): is a volatile memory containing instantiated tasks from the LTM for possible execution.
3. Behavior-Based System (**BBS**): is a repository of sensorimotor processes/procedures that can be recalled and executed by the robot.
During the execution, hierarchical tasks may be retrieved from the LTM and instantiated into the WM. The WM expands such tasks following the hierarchical specification loading additional subtasks into the memory. If retreived tasks are associated with a behavior from the BBS (i.e., concrete tasks) the associated process is recalled. This process is performed by a special behavior called **Alive**. 

Notice that SEED specifically allow multiple behaviors to be executed at the same time and exploits attentional regulations and contention scheduling for conflinct management (**competition**).

### Long-Term Memory (LTM)
Long-Term Memory (LTM) is the repository of procedural knowledge available to the robot. It stores all learned and predefined activities in the form of hierarchical, goal-directed tasks (action schemata). Tasks can be abstract (decomposable into subtasks) or concrete (primitive sensorimotor actions). Each task includes preconditions and postconditions, allowing formal reasoning and compatibility with planning methods such as HTN or STRIPS-like representations. LTM supports task retrieval, reuse, and incremental learning by storing both symbolic task structures and associated attentional regulations.

### Working Memory (WM)
Working Memory (WM) contains the currently relevant and instantiated tasks retrieved from LTM for execution or monitoring. It is structured as a hierarchical graph where nodes represent active tasks and subtasks, each associated with activation values, preconditions, and postconditions. Multiple competing or concurrent tasks can coexist in WM. Activation values are dynamically updated through top-down and bottom-up attentional influences, enabling flexible task switching, monitoring, and execution. WM therefore acts as the dynamic workspace where executive control operates.

### Behavior-Based System (BBS)
The Behavior-Based System (BBS) implements the concrete sensorimotor processes corresponding to primitive tasks in WM. Each behavior consists of:
- A perceptual schema (monitoring sensors and state variables).
- A motor schema (executing actuator commands or internal state updates).

Multiple behaviors can be enabled simultaneously and compete for shared resources. Their execution is regulated by activation levels through contention scheduling (winner-takes-all). Activation also influences monitoring frequency, allowing context-sensitive responsiveness. The BBS provides reactive control grounded in real-world interaction.

### Alive
Alive is a special behavior responsible for regulating updates in Working Memory (WM). Whenever a new (initially empty) node is allocated in WM, Alive retrieves the corresponding task schema from Long-Term Memory (LTM) and expands it by allocating its associated subtasks into WM. This expansion process is applied recursively until the full hierarchical structure of the task is instantiated, down to primitive behaviors.

In addition to managing task expansion, Alive serves as the root node of the WM hierarchy. All active tasks are ultimately grounded in this root. If Alive is removed or disabled, the entire WM structure is deallocated, effectively terminating the execution of the system.

### Competition and Emphasis
Competition arises when multiple behaviors or tasks in WM contend for shared resources. This conflict is resolved through contention scheduling based on activation (emphasis) values. Emphasis values are computed through a weighted combination of:
- Bottom-up influences (e.g., object proximity, perceptual salience).
- Top-down influences (e.g., task goals, teleological drive toward completion).

Activation propagates hierarchically through WM using weighted edges. Completed subtasks can increase the activation of parent tasks (teleology), biasing the system toward goal completion. The most emphasized behaviors win competitions (winner-takes-all), enabling smooth task switching and flexible orchestration of concurrent activities.

## Installation and execution via Docker (recomanded)

The whole SEED architecture is wrapped into a dockerized ROS2 node. Please check the [Docker]() and [ROS2]() guides for further details.

### Prerequisites (Docker installation)

Before to start, docker must be installed on your OS. For Ubuntu users you may refer to the following procedure:
```
# Add Docker's official GPG key:
sudo apt-get update
sudo apt-get install ca-certificates curl gnupg
sudo install -m 0755 -d /etc/apt/keyrings
curl -fsSL https://download.docker.com/linux/ubuntu/gpg | sudo gpg --dearmor -o /etc/apt/keyrings/docker.gpg
sudo chmod a+r /etc/apt/keyrings/docker.gpg

# Add the repository to Apt sources:
echo \
  "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.gpg] https://download.docker.com/linux/ubuntu \
  $(. /etc/os-release && echo "$VERSION_CODENAME") stable" | \
  sudo tee /etc/apt/sources.list.d/docker.list > /dev/null
sudo apt-get update

# Install the Docker packages
sudo apt-get install docker-ce docker-ce-cli containerd.io docker-buildx-plugin docker-compose-plugin

# Add docker user
sudo groupadd docker
sudo usermod -aG docker $USER
newgrp docker
```


### Create Docker Image for SEED
In order to build the package you have to create an image for seed.
NOTE: the image may take up to 3Gb of memory on your drive.
```
./docker_build.sh [image_name]
# example:
./docker_build.sh seed_img
```


### Run a container
To run SEED a container for the created image must be started, you can used the provided script:
```
./docker_run.sh [image_name] [container_name]
# example:
./docker_run.sh seed_img seed_cnt
```
The shell will be automatically attached to the container. Notice that if you close this shell, the container will be closed as well.

If you want to attach a new shell to the previously started container you can use the following script:
```
./docker_attach.sh [container_name]
# example:
./docker_attach.sh seed_cnt
```


### Execution (test)
To execute SEED simply type the following command into one of the attached shell:
```
ros2 run seed seed test
```
some default nodes will be loaded and expanded in the SEED working menmory.

To check the list of loaded nodes you can type the `listing` command into the shell.

To start the QT5 GUI you can type `gui` into the shell. 

To start the ROS2 semaphore test type `ros2 semaphore` into the shell (demo output is available in the `/semaphore/out` topic).

## Installation via apt-get (outdated and not recomanded)

This procedure is not recomanded as docker strongly simplifies installation and running on different platforms.

### Installation
In order to build the SEED package in the traditional way the following additional dependancies must be installed:
```
# standard SEED dependancies
sudo apt install swi-prolog
sudo apt install libgraphviz-dev
sudo apt install libqt5charts5-dev
sudo apt install libespeak-dev
```

Please refer to the **Dockerfile** for detailed installation instructions. 
Notice that SEED makes use of swi-prolog for the LTM functionalities, please refer to the offical [website](https://www.swi-prolog.org/) for further details.

### Execution
To execute SEED simply type the following command while a roscore is on:
```
ros2 run seed seed test
```
some default nodes will be loaded and expanded in the SEED working menmory.

To check the list of loaded nodes you can type the `listing` command into the shell.

To start the QT5 GUI you can type `gui` into the shell.




## Creating your SEED application

You may create a new SEED application by creating a new LTM or by customizing a preexisting one, but also by adding new behaviors to the BBS (add-ons). Remember that SEED is wrapped into a ROS2 node, you can either create your custom ROS2 interfaces (topics, services, etc.) within new behaviors or using bulit-in ones.    

### Create or modify a LTM
The SEED architecture is based on a hierarchical representation of tasks. Each task that can be either abstract (collection of further subtasks) or concrete (actual code). Parametric tasks are defined as prolog schemata collected into a specific LTM file from the LTM/ folder. LTM files must be named as follows:
```
seed_[YOUR_APP_NAME]_LTM.prolog
```
Where [YOUR_APP_NAME] is the name of your SEED application.

Inside the LTM, schemata are represented as follows:
```
seed_[YOUR_APP_NAME]_LTM.prolog
```

Different LTM files can be used to specify the set of tasks in the behavioral repository of the system.

### Add a new behavior to the BBS
Behaviors of the system can be found in the [BBS](BBS/) folder and are implemented as custom C++ classes extending the Behavior class defined [here](include/seed.h#L885-L1415).

To add a new behavior, you can add a new class (.cpp and .h files) within the BBS folder. An example of behavior can be found [here](BBS/template/). Notice that each behavior is uniquelly identified by the *behavior_name* string (example in the template class can be found [here](BBS/template/template.cpp#L18)). Custom code of a behavior can be specified within the class constructor an by implementing the following functions:
- [class_name]::start() → this function is called just once, when the behavior is invoked.
- [class_name]::perceptualSchema() → this function is continuously called throughout the whole behavior lifespan. The code whithin this function is executed either the task is enabled or disabled. It has a boolean return value.
- [class_name]::motorSchema() → this function is continuously called when the behavior is enabled, i.e., **only if** at least one node associated to that behavior in the WM is enabled **and** if the return value of the perceptual schema is true.
- [class_name]::exit() → this function is called just before the behavior is removed from execution.

The activation rate of behaviors (perceptual and motor schemata) is automatically computed from the behavior's emphasis value, however, it is possible to force a custom rate by calling the `this->setRate(RATE_HERE)` function within the perceptual schema.

Each behavior can also manipulate the WM either by adding/removing tasks or by reading/writing the value of shared variables. To do that, the following functions are provided by the Behavior class:
- Behavior-related Utilities
    - arg(int i, bool warning = true) → Returns the i-th argument of the behavior. If i is out of range, optionally prints a warning and returns an empty string.
- Working Memory (WM) Utilities
  - wm_lock() → Locks the WM mutex (memMutex) to guarantee thread-safe and atomic access.
  - wm_unlock() → Unlocks the Working Memory mutex.
  - wm_get_associated_nodes() → Returns all WM_node* associated with this behavior instance.
    ⚠️ Requires WM to be locked before calling.
  - wm_remove_associated_nodes() → Removes all WM nodes associated with this behavior. Since all nodes are removed, the behavior is effectively exited.
    ⚠️ Requires WM to be locked before calling.
  - wm_get_child_nodes() Returns the children of all nodes associated with this behavior. The result is a matrix structure: [associated_node][child_node]
    ⚠️ Requires WM to be locked before calling.
  - wm_add_child_node(std::string child_instance) → Adds a child node (identified by child_instance) to each associated node. Returns the list of newly created WM_node*.
    ⚠️ Requires WM to be locked before calling.
  - wm_remove_child_node(std::string child_instance) → Removes child nodes with the given instance that belong to this behavior.
    ⚠️ Requires WM to be locked before calling.
- Working Memory Variables (WMV) Interface
  - wmv_compete(receiver, var, value) → Registers this behavior as a candidate for modifying a shared variable. Returns:
    - 1 → this behavior won the competition
    - 0 → did not win
  - wmv_withdraw(var) → Removes this behavior from the competition for the specified variable.
  - wmv_solve(var, persistence = true) → Resolves competition and selects a winner based on emphasis. If persistence is true, the previous winner may persist if no stronger candidate exists. After solving, the competition is reset. Returns the selected value.
  - wmv_solve_once(var) → Resolves competition without resetting it. Candidates remain registered unless explicitly removed. Returns the selected value.
  - wmv_set(var, value) → Directly sets the variable value, bypassing competition.
  - wmv_get(var) → Returns the current value of the variable for this behavior.
  - wmv_wait(var, value) → Blocks execution until the variable reaches the specified value. Internally releases and reacquires the WM mutex while waiting.
    ⚠️ Blocking call — the behavior will pause until the condition is met.

### ROS2 interface (ros_behaviors)
TODO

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
Funded by the European Union. Views and opinions expressed are however those of the author(s) only and do not necessarily reflect those of the European Union or the European Health and Digital Executive Agency (HADEA). Neither the European Union nor HADEA can be held responsible for them. 
EU -HE Inverse - Grant Agreement 101136067 

# License
This project is licensed under the MIT License.
You are free to use, modify, and distribute this software with proper attribution. See the LICENSE file for details.