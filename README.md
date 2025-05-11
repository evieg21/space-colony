# SpaceColony

## Description

You are the Chief Logistics Officer of a Mars Colony. Due to a solar storm, several supply 
routes between domes (cities) and research stations have been disrupted. Your task is to 
optimize supply delivery using graph algorithms. 

### Missions

**List of Status :**

![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
![IN PROGRESS](https://img.shields.io/badge/IN%20PROGRESS-%F0%9F%92%BB-e6a1ff?labelColor=d663ff&style=for-the-badge)
![to do](https://img.shields.io/badge/to%20do-%E2%9D%A4-f797b5?labelColor=fa6e9a&style=for-the-badge)
![DELAYED](https://img.shields.io/badge/DELAYED-%E2%9A%A0%EF%B8%8F-ff7a7a?labelColor=fc5151&style=for-the-badge) 

#### Mission 1: Route Assessment 
In charge : **Evie** _a.k.a_ [@galli](https://gitlab.esiea.fr/galli)
1. Display all routes and their conditions. 
2. Identify all stations reachable from the main dome (account for damaged routes). 
3. List unreachable stations post-solar storm. 

-> Status : ![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
-> Notes : create a system to genrate a graph with random value in order to apply the mission 1 on it

#### Mission 2: Supply Zone Identification
In charge : **Evie** _a.k.a_ [@galli](https://gitlab.esiea.fr/galli)
1. Find groups of stations where supplies can be rerouted internally (no need to pass by a station belonging to a different group).

-> Status :![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
-> Notes : Difficult to understand clearly the tasks.

#### Mission 3: Optimal Supply Paths 
In charge : **Athenais** _a.k.a_ [@mendy](https://gitlab.esiea.fr/mendy)
1. Compute shortest paths from the main dome to all stations. 
2. If a route fails, suggest alternate paths in real time.

-> Status : ![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge) 
-> Notes : Choose djikstra algorithm (in order to find the shortest path according to a precise vertex). Also because distances can't be negative and djikstra doesn't allow negative values.
TO CORRECT : Optimisation problems for the path to be efficient according to the condition.

#### Mission 4: Critical Route Shielding 
In charge : **Athenais** _a.k.a_ [@mendy](https://gitlab.esiea.fr/mendy)
1. Identify routes to shield from radiation to ensure full connectivity at minimal cost. 

-> Status : ![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
-> Notes : Adapt graph to be able to move the vertex in order to improve visbility of shield work.

#### Mission 5: Robot Fleet Allocation 
In charge : **Athenais** _a.k.a_ [@mendy](https://gitlab.esiea.fr/mendy)
1. Each route has a limited drone capacity. Maximize robot deliveries to stations, respecting route capacities and urgency (medical > oxygen > food). 
2. Prioritize stations and display allocated robots. 

-> Status : ![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
-> Notes : difficulties to understand clearly the system at first. Use of flow network to frame the robot allocation system

#### Mission 6: Drone Inspection Scheduling 
In charge : **Evie** _a.k.a_ [@galli](https://gitlab.esiea.fr/galli)
1. Schedule drone inspections to avoid conflicts (no two drones at the same station 
simultaneously).

-> Status : ![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
-> Notes : Difficulties to understand the context meaning of "schedule". is it according to time in which level days or hour or else?? Finally achieve to make appear the drone name and its time schedule by clicking on a station to obtain the details.

#### Bonus 1: Drone Tour Optimization 
In charge : 
* **Evie** _a.k.a_ [@galli](https://gitlab.esiea.fr/galli)
* **Athenais** _a.k.a_ [@mendy](https://gitlab.esiea.fr/mendy)
1. Plan a drone tour that inspects all functional routes in one trip, if possible.

-> Status : ![Done](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
-> Notes : Animated a moving drone on the graph. Use of stack structure with Chinese Postman Problem (CPP).

## Visuals
Main menu first visual
![MainMenu0](/uploads/7b39975dd3d12ed8fc0f2bad113a59b5/MainMenu0.png)

Test displaying a graph of 10 vertices with Raylib
![graph-test10](/uploads/b7ae830bf4a7322fe20b9599dae87b09/graph-test10.png)

## Language

![language](https://img.shields.io/badge/language-%F0%9F%94%8E-7e9fc4?labelColor=00599C&style=for-the-badge&logo=C)
* **C language** 

## Getting started

Use of Makefile: To compile the project, just run: make 
Graphic user interface with raylib : The GUI was created using the Raylib library. It displays the supply network, allows interaction with domes and stations, and shows results visually (e.g., paths, drones, statuses). You can moves the nodes around as you please !

### Project Structure

spacecolony/ 
├── assaets/ 
│ ├── back3P.png
│ ├── back4B.png
│ ├── back5P.png
│ ├── cyberpunkCity.png
│ ├── depot.png
│ ├── dome.png
│ ├── drone.png
│ ├── FondSpaceDet1.png
│ └── station.png
│ 
├── include/ 
│ ├── graph.h
│ ├── interface.h
│ └── missions.h 
│ 
├── src/ 
│ ├── graph.c 
│ ├── interface.c
│ ├── main.c 
│ └── missions.c 
│ 
├── Makefile 
└── README.md

## Launch

How to launch our Project : After compiling, run the executable with: ./spacecolony

## Usage

Use examples liberally, and show the expected output if you can. It's helpful to have inline the smallest example of usage that you can demonstrate, while providing links to more sophisticated examples if they are too long to reasonably include in the README.

## Built with

![Visual Studio Code](https://img.shields.io/badge/Visual%20Studio%20Code-%3C/%3E-b5dfff?labelColor=78c2fa&style=for-the-badge)
* [Visual Studio Code](https://code.visualstudio.com) - Code Editor

![Raylib](https://img.shields.io/badge/Raylib-%E2%9A%99%EF%B8%8F-c4c4c4?labelColor=a1a1a1&style=for-the-badge&logo=raylib&logoColor=white)
* [Raylib Graphics library](https://www.raylib.com/) - Graphics library 

![GitLab](https://img.shields.io/badge/GitLab-%F0%9F%93%9C-ffa77a?labelColor=FC6D26&style=for-the-badge&logo=GitLab&logoColor=white)
* [Gitlab ESIEA](https://gitlab.esiea.fr/) - Version control


## Authors and acknowledgment

* **Evie** _a.k.a_ [@galli](https://gitlab.esiea.fr/galli)
* **Athenais** _a.k.a_ [@mendy](https://gitlab.esiea.fr/mendy)

## Project status

![DONE](https://img.shields.io/badge/Done-%E2%9C%94-7ed9c0?labelColor=40b897&style=for-the-badge)
  =>  **Done ! ^^**