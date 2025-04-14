# SpaceColony

_(some great badges to use below)_

[![forthebadge](http://forthebadge.com/images/badges/built-with-love.svg)](http://forthebadge.com)  [![forthebadge](http://forthebadge.com/images/badges/powered-by-electricity.svg)](http://forthebadge.com)

## Description

You are the Chief Logistics Officer of a Mars Colony. Due to a solar storm, several supply 
routes between domes (cities) and research stations have been disrupted. Your task is to 
optimize supply delivery using graph algorithms. 

### Missions
#### Mission 1: Route Assessment 
1. Display all routes and their conditions. 
2. Identify all stations reachable from the main dome (account for damaged routes). 
3. List unreachable stations post-solar storm. 

-> Status : to do

#### Mission 2: Supply Zone Identification 
1. Find groups of stations where supplies can be rerouted internally (no need to pass by a station belonging to a different group).

-> Status : to do

#### Mission 3: Optimal Supply Paths 
1. Compute shortest paths from the main dome to all stations. 
2. If a route fails, suggest alternate paths in real time.

-> Status : to do

#### Mission 4: Critical Route Shielding 
1. Identify routes to shield from radiation to ensure full connectivity at minimal cost. 

-> Status : to do

#### Mission 5: Robot Fleet Allocation 
1. Each route has a limited drone capacity. Maximize robot deliveries to stations, respecting route capacities and urgency (medical > oxygen > food). 
2. Prioritize stations and display allocated robots. 

-> Status : to do

#### Mission 6: Drone Inspection Scheduling 
1. Schedule drone inspections to avoid conflicts (no two drones at the same station 
simultaneously).

-> Status : to do

#### Bonus 1: Drone Tour Optimization 
1. Plan a drone tour that inspects all functional routes in one trip, if possible.

-> Status : to do

## Visuals

To complete later..

## Language

* **C language** ![C](https://img.shields.io/badge/c-%2300599C.svg?logo=c&logoColor=white)

## Getting started

Use of Makefile: ..
Graphic user interface with raylib : ..

### Project Structure

spacecolony/ 
├── include/ 
│ ├── graph.h 
│ ├── missions.h 
│ └── utils.h 
│ 
├── src/ 
│ ├── graph.c 
│ ├── main.c 
│ ├── missions.c 
│ └── utils.c 
│ 
├── Makefile 
└── README.md

## Launch

How to launch our Project :...

## Usage

Use examples liberally, and show the expected output if you can. It's helpful to have inline the smallest example of usage that you can demonstrate, while providing links to more sophisticated examples if they are too long to reasonably include in the README.

## Built with

![Visual Studio Code](https://img.shields.io/badge/Visual%20Studio%20Code-0078d7.svg?logo=visual-studio-code&logoColor=white)
* [Visual Studio Code](https://code.visualstudio.com) - Code Editor

![RayLib](https://img.shields.io/badge/RAYLIB-FFFFFF?style=for-the-badge&logo=raylib&logoColor=black)
* [Raylib Graphics library](https://www.raylib.com/) - Graphics library 

![GitLab](https://img.shields.io/badge/gitlab-%23181717.svg?logo=gitlab&logoColor=white)
* [Gitlab ESIEA](https://gitlab.esiea.fr/) - Version control


## Authors and acknowledgment

* **Evie** _a.k.a_ [@galli](https://gitlab.esiea.fr/galli)
* **Athenais** _a.k.a_ [@mendy](https://gitlab.esiea.fr/mendy)

## Project status

In progress ! ^^