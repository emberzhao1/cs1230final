## Project 6: Final Project Gear Up

The project handout can be found [here](https://cs1230.graphics/projects/final/gear-up).

### Test Cases

Insert your test cases here. Be sure to include images/videos as needed!
#### Particle Systems Features Test Cases - Water droplets
My test cases show that I'm able to generate water droplets at any speed of my choice, any amount of my choice and any direction to match whatever scene I'd like. I can also change the properties of the droplet to make it more realistic by changing the opacity or other characteristics that make up a raindrop. For the purposes of project 7, I will likely only be using test case 1 since I am simulating slow water drops from the ceiling of the tunnel. 

1. 1 droplet per 2.5 seconds


https://github.com/user-attachments/assets/0c897b01-ba9d-41bf-a12f-acb5e047d628


2. few droplet per 2.5 seconds - with randomized number of drops & randomized drop directions


https://github.com/user-attachments/assets/379ad6fc-9389-4643-a98c-9faa51d077f7


4. rapid droplet spawning - with randomized number of drops


https://github.com/user-attachments/assets/2f691ecf-8962-47b3-b3a3-ec5fd22a8fbc

5. slow droplet speed with 15% opacity droplet (mostly transparent)


https://github.com/user-attachments/assets/e5af50a0-4ba7-46a2-bc35-68c7299d9272



6. slow droplet speed with 100% opacity droplet (less transparent)


https://github.com/user-attachments/assets/d15f0745-acd9-4e71-ac79-3c1a2689d312



#### Camera Path Feature Test Cases
I am showing that my pre-defined camera path is able to handle having no keyframes (where it doesn't move along any path), a continuous loop of the given keyframes, a single loop of the keyframes where it stops after one iteration, and changing the look positions during the keyframes. This implementation allows me to easily adjust my keyframes to the specific scenes at hand.

1. empty keyframes


https://github.com/user-attachments/assets/160b5d1f-f19c-4c7a-bdff-719c21f3f615



2. looping keyframes




https://github.com/user-attachments/assets/fe14ccb8-dfbc-4b0c-a320-46721c6b3cda




3. single loop keyframe



https://github.com/user-attachments/assets/ae273feb-83fa-49d7-8e11-6a6273a642a0



4. moving look positions



https://github.com/user-attachments/assets/7997e41d-c186-42ef-8b1a-dd8d8a732eb9



### Design Choices

 To achieve natural weather behavior for the raindrop affect, the particle system uses a stochastic spawning model with pseudo-random distribution functions to generate up to three droplets per burst segment every 2.5 seconds, utilizing delta-time integration inside the main timer loop to guarantee frame-rate-independent motion. The system is fully encapsulated inside a dedicated particle class to isolate physics lifecycle management, sending individual model transform matrices to the GPU while leveraging OpenGL alpha blending to render semi-transparent water droplets. Similarly, the camera path feature keeps keyframe timestamps, 3D positions, and focus vectors encapsulated directly within the camera class, while the main application tracks global animation time and normalizes local progress across keyframe intervals to smoothly interpolate camera position and orientation. By explicitly configuring matching position and orientation values for the first and final keyframes, the camera generates a seamless, closed-loop trajectory that continuously rebuilds the camera view matrix on every frame.

### Collaboration/References
Particle Systems - https://www.opengl-tutorial.org/intermediate-tutorials/billboards-particles/particles-instancing/
Camera Paths - https://publications.scss.tcd.ie/tech-reports/reports.94/TCD-CS-94-18.pdf
### Known Bugs
N/A
### Extra Credit
N/A
