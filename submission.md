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

5. slow droplet speed


https://github.com/user-attachments/assets/a6f4e46b-50fd-46a5-b105-02984ebe4f73


6. slow droplet speed with higher opacity droplet (less transparent)
   

https://github.com/user-attachments/assets/389dd1bd-a00a-412a-9c19-f5c59fa29068



#### Camera Path Feature Test Cases
I am showing that my pre-defined camera path is able to handle having no keyframes (where it doesn't move along any path), a continuous loop of the given keyframes, a single loop of the keyframes where it stops after one iteration, and changing the look positions during the keyframes. This implementation allows me to easily adjust my keyframes to the specific scenes at hand.

1. empty keyframes


https://github.com/user-attachments/assets/98dea051-98be-4213-8332-36efd8d8c98e


2. looping keyframes


https://github.com/user-attachments/assets/0562b11b-fee5-425b-bae3-66375143e36c


3. single loop keyframe


https://github.com/user-attachments/assets/88a67d0c-1201-4f91-b41a-a08ec2ba597e


4. moving look positions


https://github.com/user-attachments/assets/e6aad2e0-5be9-46ef-ade9-8d4818856a13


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
