# Anna's Lab Notebook

## 8/26/2026

### Objectives:
- Brainstorm ideas for an ECE 445 Senior Project

### Accomplishments: 
I began with listing general categories for which we could implement a helpful and impactful device for (disabilities, gender inequality, wasting food), and after that I moved on to brainstorming ideas for projects that would help with my hobbies (guitar, painting, etc.). Then I had a couple ideas:

Pasted from my brainstorm document:
``` 
- Bike Music controller? → how is this different from just putting your phone on the bike?
- A fan that detects where people are and rotates to point at people 
- A device that helps you practice active recall
- A headband that detects sounds and vibrates in that direction letting the user know where the sound is coming from?
- Alarm with a camera that checks if someone got out of bed
```

But eventually I settled on a menstrual product bathroom checker and wrote a draft RFA for it!
```
Menstrual Product Bathroom Checker

Problem:
Finding menstrual products on a college campus can be unexpectedly difficult. At UIUC, some bathrooms may have menstrual products available while others may be empty or not stocked at all. When someone unexpectedly needs a product, they may have to check multiple bathrooms or ask staff where products are located. This can be inconvenient, time-consuming, and especially frustrating when they are in a hurry.

There is currently no centralized way for students to determine which campus bathrooms have menstrual products available and how much stock remains.

Solution: 
We propose an IoT-based system that monitors menstrual-product availability in bathrooms across UIUC and makes this information accessible through an app.

Small weight sensors would be installed underneath or inside product-storage areas. As products are removed, the change in weight could be used to estimate how many products remain. Each sensor would periodically transmit its measurements to a centralized server.

The mobile application would aggregate this information and display nearby bathrooms along with their estimated product availability. Users could quickly identify the closest bathroom with products rather than searching multiple locations.

The system could also provide useful information to campus facilities staff. When a bathroom's supply falls below a predefined threshold, the system could automatically flag the location for restocking.

Goals: 
Measure menstrual product levels using a compact low-power weight sensor system
Detect product usage and restocking
Wirelessly transmit sensor data
Store and organize inventory data for each bathroom
Display bathroom locations and product availability on a mobile app
Show when inventory was last updated
Allow users to report inaccurate information
```


## 9/16/2026

### Objectives:
- Learn how to solder a PCB 
- Work on finishing our project proposal

### Accomplishments:
We got our board today for the soldering assignment and we were able to solder all of the components onto it. This was my first time soldering so it was good practice for when we have to solder our actual PCB. We finished our soldering demo and were able to get the LED to blink. Our final board will have some similarities to this board, such as the USB port and level shifter. The main differences will be that we need to connect the ToF sensors and power the board using batteries.

We are considering using the ESP32-C3 since it has fewer pins and would be easier to solder. We also want to try using a stencil next time instead of soldering everything by hand.

I also spent some time looking into how we want to develop our app. Right now, I am deciding between React, Flutter, and Android Studio. However, I am leaning towards React since I have the most experience with it. Most of our proposal is done, and we just have a few things left to finish before the end of the week.


## 9/18/2026

### Objectives:
- Research frontend and backend frameworks
- Finish project proposal

### Accomplishments: 
We finished our project proposal this week and decided what we want to use for each of our subsystems. For the software, I decided to use FastAPI with Python for the backend and PostgreSQL for storing the product counts and dispenser locations. We also ended up choosing React for the user interface.

I will need to program the ESP32 to communicate with both ToF sensors over I2C. Since we know the approximate height of a pad and tampon, I can use the distance measurements to calculate how many products are left in each stack. I will also need to figure out how to send this data to the backend over Wi-Fi and control the status LEDs on the board.



## 9/21/2026

### Objectives: 
- Prepare the PCB design
- Finish the team contract

### Accomplishments: 

Erin began working on the schematic for our PCB. Once she has more of it done, Sarah and I will go through the schematic and see if anything needs to be changed. Since we are still figuring out some parts of our design, we plan on using our first PCB to test our components before moving on to the final design.

We also completed our team contract today and discussed what we expect from each other throughout the semester. One thing we still need to work out is when we can all meet outside of class since our schedules are pretty different. 


## 10/5/2026

### Objectives:
Design a sturdy and functional menstrual product dispenser in Fusion 360 that accommodates the dimensions of the pads and tampons used in the ECE Building. Ensure that the design also fits within the build volume of the Bambu Lab X1 Carbon 3D printer.

### Accomplishments: 
I began by renewing my Fusion 360 educational license so that I could start working on the design.

Before creating my own model, I researched existing menstrual product dispenser designs to find inspiration for a simple and durable structure. I came across this [menstrual product dispenser design](https://www.printables.com/model/1333118-menstrual-product-dispenser) on Printables and liked its simplicity. I imported the model into Fusion 360 to see whether I could modify it to fit our project's requirements.

However, modifying the existing model proved difficult because the imported file did not contain the original sketches or design history. As a result, I decided to create my own dispenser from scratch, using the original model as inspiration.

Before beginning, I made sure to have the dimensions of the pads and tampons that the dispenser would hold. I then designed the dispenser in Fusion 360, keeping both the product dimensions and the printer's build volume in mind. Throughout the process, I also refreshed my CAD skills, as it had been a while since I last used Fusion 360.

By the end, I successfully created separate 3D models for the dispenser box and its lid. Both models are linked below:

[View the 3D dispenser box model](https://github.com/annwilkowski/Menstrual-Product-Bathroom-Tracker/tree/main/notebooks/Anna/3D-Print/Dispenser_Box.stl)

[View the 3D dispenser lid model](https://github.com/annwilkowski/Menstrual-Product-Bathroom-Tracker/tree/main/notebooks/Anna/3D-Print/Dispenser_Lid.stl)





## 10/7/2026

### Objectives:
- 3D print the dispenser box and lid designed in Fusion 360. 

### Accomplishments: 
I was unable to print the models because Design Reviews were still taking place in the room with the 3D printer. However, I downloaded Bambu Studio and used it to slice both the dispenser box and lid models, generating the files needed for 3D printing. This allowed me to prepare both models for printing once the printer became available. 

[Link to dispenser box gcode file](https://github.com/annwilkowski/Menstrual-Product-Bathroom-Tracker/tree/main/notebooks/Anna/3D-Print/Dispenser_Box.gcode.3mf)
[Link to dispenser lid gcode file](https://github.com/annwilkowski/Menstrual-Product-Bathroom-Tracker/tree/main/notebooks/Anna/3D-Print/Dispenser_Lid.gcode.3mf)



## 10/8/2026

### Objectives:
- 3D print the dispenser box and lid using the Bambu Lab X1 Carbon printer

### Accomplishments: 
I received approval from a TA to use the 3D printer and began the printing process. I encountered a minor issue with the SD card, which needed to be formatted correctly for the printer to recognize it. However, I was able to resolve this using the printer's built-in formatting option.

After resolving the issue, I continued with printing the models. A video of the printing process is linked below.

https://github.com/user-attachments/assets/e5601daa-3ff7-4bc9-b9ca-7f1c021ac2bc





## 10/10/2026

### Objectives:
- Make modifications to the box lid to make it fit the dispenser box better

### Accomplishments: 
After reviewing the original dispenser lid design, I realized that I had made a few mistakes. The lid was inverted relative to the dispenser box, and some of my original dimensions were incorrect, preventing the two components from fitting together properly.

I returned to Fusion 360 and modified the lid to correct its orientation and dimensions. After making these adjustments, I exported an updated STL file and used Bambu Studio to generate a new sliced file for printing.

The updated design and printing files are linked below:

[View the 3D dispenser lid 2.0 model](https://github.com/annwilkowski/Menstrual-Product-Bathroom-Tracker/tree/main/notebooks/Anna/3D-Print/Dispenser_Lid_2.0.stl)

[Link to dispenser lid 2.0 gcode file](https://github.com/annwilkowski/Menstrual-Product-Bathroom-Tracker/tree/main/notebooks/Anna/3D-Print/Dispenser_Lid_2.0.gcode.3mf)


Finally, I successfully printed the completed dispenser and confirmed that the box and lid fit together properly. The final design is fully assembled and functional, as shown in the image below. 

<img src="3D-Print/Dispenser.jpg" alt="Final Image of Printed Menstrual Product Dispenser" width="25%">



## 10/12/2026
### Objectives:
- Get the breadboard demo working

### Accomplishments:
Erin, Sarah, and I worked on getting arduino IDE to work with our ESP32 so that we could program it. After figuring that out, we were able to get the ESP32 to light up LED's and get an ultrasonic sensor to correctly measure distance which would later become our ToF sensors. 



## 10/22/2026
### Objectives:
- Begin backend development
- Think about how to do power conservation
### Accomplishments:
I started looking into how to set up the backend using FastAPI and PostgreSQL. I decided to run both locally on my laptop for now since we don't need to host the server anywhere for our demo. I also started figuring out what information needs to be stored in the database. Each dispenser will need an ID, location, pad count, tampon count, and a timestamp of when it was last updated.

Originally, I wanted the ESP32 to take measurements whenever a user requested information from the app. However, I still need to figure out how this would work if the ESP32 is in deep sleep.


## 10/27/2026
### Objectives:
- watch a FastAPI and PostgreSQL tutorial
### Accomplishments:
Skimmed through the tutorial below to get a better feel for how it works:
https://www.youtube.com/watch?v=7AMjmCTumuo&list=PL-osiE80TeTsak-c-QsVeg0YYG_0TeyXI&index=4 



## 11/1/2026
### Objectives
- Brainstorm ideas for how often to measure sensors while considering battery conservation
### Accomplishments
Revisiting power consumption:
We were thinking about designing it so that the box only updates the database when the app requests an update. But the thing is, keeping the lorawan in the receiving state and listening for requests would drain battery. 

Technically, it would save more power if we just woke up the sensors to check the product amount every ten minutes or so rather than waking up the lorawan to check if there are any outgoing requests from the app. The problem is this wouldn't reach our timing requirement defined in our project docs. 

Maybe to satisfy design requirements, we could use the button on the PCB itself as Erin suggested earlier to signify when a product is taken or refilled. That would allow us to wake the lorawan only when the button is pressed and would meet timing constraints much easier. Also, we can just mention in our demo that a different mechanical implementation in the future would be ideal.


## 11/2/2026
### Objectives: 
- Pick an idea for how often to measure sensors while considering battery conservation
- Get the PostgreSQL database running with FastAPI, and show it work in the /docs page 
### Accomplishments: 
I'm going for some sort of five minute cooldown timer on the ESP32 that would make everything go to sleep, including the ESP32. The ESP32 would wake up after 5 minutes, turn on the sensors measure the products with tof and compare the amount with the cached data (aka how much product it measured last time). If the amount differs, then it would turn on WiFi (Lorawan in the future) and send updated data. If the amount doesn't differ it goes to sleep and never turns the WiFi on.

This should theoretically save us a lot of battery since keeping WiFi (or Lorawan) on is apparently very draining.


## 11/3/2026
### Objectives: 
- Set up PostgreSQL
- Connect the database to FastAPI
### Accomplishments:
I worked on setting up PostgreSQL on Ubuntu using WSL. I created a database for our project and set up the connection between FastAPI and PostgreSQL using SQLAlchemy. I also created the dispenser table and added some sample dispensers so that I could test the backend without needing the ESP32 to be connected yet.


## 11/10/26
### Objectives:
- Set up the React frontend
- Create a layout for the dispenser information
### Accomplishments:
I started working on the React frontend. Instead of displaying the dispenser information in a table, I wanted each dispenser to have its own card with its location and the number of pads and tampons available. I also worked on code to retrieve the dispenser data from the backend and starting working on some user interfaces such as the dispenser search bar, etc.


## 11/11/26
### Objectives:
- Implement Geolocation browser API in frontend 
- Add sorting and filtering for dispensers
### Accomplishments:
Today I worked on getting the user's location through the browser's Geolocation API. I used the Haversine formula to calculate the distance between the user and each dispenser based on their latitude and longitude. This allows the dispensers to be sorted by distance. I also added options to search for dispensers and filter them based on product availability. I needed to account for cases where the user denies location access or their location cannot be obtained.



## 11/18/26

### Objectives: 
- Finish one revision of v3 of our board
- Improve the appearance of the website

### Accomplishments: 
Erin and Sarah worked on soldering one of our v3 PCB's while I worked on revising the ToF sensor code with Sarah as well. We tested the MCU and we were able to get a simple code to run so that we could get started with testing the ToF sensors during or after fall break

I also spent more time working on the appearance of the website since the initial design was a little cluttered. I worked on the Flow Sense logo, colors, dispenser cards, and overall layout. I also looked into adding a map to the right side of the page, since I thought that could help the user better visualize where they are and where the nearest dispensers are too. 

I fixed an issue with how the timestamp was displayed when a dispenser had not received a measurement yet. I also went through the CSS to see if there were any unnecessary or repetitive sections that could be removed.


## 11/29/26

### Objectives:
- Get the ESP32 to update the backend through WiFi

### Accomplishments: 
I was able to create a code that would allow the ESP32 to push data to the backend and subsequently update the database for the frontend to access. 



## 11/30/26 

### Objectives: 
- Add PCB and battery housing to product box
- Code ESP32 for mock demo tomorrow

### Accomplishments: 
I decided to print attachments to store the PCB and the battery pack with the dispenser. We also needed a way to wire the ToF sensors to the inside of the lid. That's where we decided to print extra compartments for the PCB and the battery pack to be attached to the original dispenser design and added a hole to the original dispenser lid for wiring. 

I also worked on coding the ESP32 so that it could trigger a measurement on the ToF sensors and update the backend everytime I pressed "enter" into the serial monitor. I decided the "enter" code would be more practical for a demo than using the actual 10 minute sleep timer we were planning on using for our final product. 

<img src="./3D-Print/final_dispenser.png" alt="" width="50%">




## 12/1/26

### Objectives: 
- Prepare for the mock demo

### Accomplishments: 
Sarah and I spent some time testing and calibrating the ToF sensors. We were getting pretty consistent measurements for the pads, so we used a trendline to determine the empty stack height and individual pad height. However, once we got below four tampons, the sensor readings became inaccurate. We think this is because the compartment is too narrow and the infrared light is reflecting off the walls.

<img src="./Sensors/pad_chart.png" alt="" width="50%">
<img src="./Sensors/tampon_chart.png" alt="" width="50%">

One thing we want to try is covering the inside walls with black construction paper to reduce reflections. Looking back, the VL53L1X would have probably been a better choice for the tampon compartment since we could adjust its field of view.

Aside from the tampon sensor issue, everything worked as expected during our mock demo and presentation.


## 12/2/26

### Objectives: 
- Try adding black paper to the tampon compartment to reduce wall reflections

### Accomplishments: 
I tried to add black construction paper to the inside of the tampon compartment in the dispenser to reduce wall reflections. However, the sensor was still reflecting off of the walls similarly to if there was no black paper on the walls. I continued to brainstorm possible solutions to our reflection problem. 


## 12/3/26

### Objectives: 
- Try to reduce or eliminate wall reflections in the tampon compartment

### Accomplishments: 
I reached out to a physics major interested in optical technology in order to discuss possible solutions to our sensor issue. We discussed multiple solutions, such as a collimating lens, creating some sort of aperture, and finally after enough research we found that maybe electrical tape would absorb more infrared light than black construction paper. 

We tried wrapping electrical tape around the construction paper and stuck it to the inside of the dispenser compartment and found that it reduced the wall reflections enough for us to accurately detect an empty tampon compartment. I graphed the results: 

<img src="./Sensors/fixed_tampon_chart.png" alt="" width="50%">

I then asked Sarah if she could help with retaping the box since the layers of tape, paper, and tape were proving to be too thick to allow the tampons to slide through the dispenser easily. 


## 12/7/26 

### Objectives: 
- take location and wifi data speed measurements for presentation
- finish final presentation

### Accomplishment:
Today I worked on taking some measurements for location accuracy using the browser's Geolocation API. The .accuracy property returns an estimated accuracy radius in meters with a 95% confidence level. 

| Trial | Estimated Accuracy Radius (m) |
|-------|-------------------------------|
| 1     | 26                            |
| 2     | 23                            |
| 3     | 26                            |
| 4     | 28                            |
| 5     | 28                            |

*Reported Location Accuracy from the Geolocation API*

The average reported accuracy radius from the Geolocation API was 26.2 meters

I also worked on getting time measurements for the total time it takes the system to update measuremnts  from the sensor measurement trigger to the inventory calculation, transmission to the backend, database update, and then successful HTTP response back to the ESP32. 


| Trial | Time (ms) | Trial | Time (ms) |
|-------|-----------|-------|-----------|
| 1     | 916       | 6     | 683       |
| 2     | 666       | 7     | 919       |
| 3     | 667       | 8     | 752       |
| 4     | 674       | 9     | 662       |
| 5     | 913       | 10    | 663       |

*Total Update Time*

The average time from triggering a sensor measurement to receiving a successful HTTP response was 751.5 ms. We were also able to finish the rest of the final presentation today so that we can present tomorrow!
