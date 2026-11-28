## Project 6: Final Project Gear Up

The project handout can be found [here](https://cs1230.graphics/projects/final/gear-up).

### Test Cases

Insert your test cases here. Be sure to include images/videos as needed!
#### Particle Systems Features Test Cases - Water droplets

1. 1 droplet per 2.5 seconds

2. few droplet per 2.5 seconds - with randomized number of drops & randomized drop directions

4. rapid droplet spawning - with randomized number of drops & randomized drop directions

#### Camera Path Feature Test Cases

1. empty keyframes

2. looping keyframes

3. single loop keyframe

4. moving look positions

### Design Choices

For the droplets, I thought it would be more realistic to have a random number of particles that generate every couple of seconds. I did this using the rand() and % functions, allowing up to 3 droplets for each segment.
I chose to have the particle system within its own class for modularity. I also chose to keep camera keyframe information inside the camera class to keep information as separated as possible.

### Collaboration/References
Particle Systems - https://www.opengl-tutorial.org/intermediate-tutorials/billboards-particles/particles-instancing/
Camera Paths - https://publications.scss.tcd.ie/tech-reports/reports.94/TCD-CS-94-18.pdf
### Known Bugs
N/A - issue with resizing the main window bug not caught from project 5
### Extra Credit
N/A