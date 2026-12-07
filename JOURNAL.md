---

Title : Mosh
Author : Sarthak Juneja
Description : A small scale custom built drone on ESP32 architecture. Ultra light in weight, affordable, ideal first build and not painful to break. It uses cheap brushed motors and easily available sensors. Battery is one thing a little hard to get the exact one, but there is enough headroom for something a few grams heavier, I aimed for a Sub-50 gram build.
Created at: 2026-11-17
---

# 11/17/2026: Made a rough Design layout and reseached parts

_Time spent: 3h_

Spent the day researching ideal parts for such a drone, took weight and performance into account to eliminate multiple options of items and find out ideal products since i had to make an BOM (not finalized yet), Kept an eye on any incompatabilities by constantly checking over google, read a couple datasheet to ensure the motors don't struggle and fought with the whole internet trying to get sources where those items are in stock and don't require a head for delivery fees. Furthermore I also drew a rough deisgn in my head and made a few fine adjustments to make it better resilient from splitting along the fibres (wooden frame design) and also not twist itself to death. Noted down these points into a notebook as a rough schematic before I start CAD testing them to make the design stronger. I COULDN'T manage to record this session since I had some problem with Wifi today, so i just did the research on my phone (Unlimited 5G lol) and drew the Drona-lisa. (I'll ensure next journals are accompanied with either lapse or hackatime :)

![Notebook img 1](https://cdn.hackclub.com/01a216c0-afbf-7233-b5f9-3b2ea6814dc3/WhatsApp%20Image%202026-11-18%20at%2000.23.20.jpg)
![Notebook img 2](https://cdn.hackclub.com/01a216c0-9cc5-7506-8377-6b01821c5306/WhatsApp%20Image%202026-11-18%20at%2000.23.12.jpg)

**Total time spent : 3 hours**

---

# 11/23/2026: Modeled the frame in fusion 360

_Time spent: 1.5h_

Spent my time modelling the desired design into fusion 360, also made adequate cuts to reduce weight. I did half of this on november 18th but forgot to journal and then didn't get time due to olympiad and staff, so including that lapse in this. Also tried using the assembly feature for the first time but ended up using the normal design part because that's more precise for me right now. Also spent some time to understand Stress simulations to perform on the frame (tho i'll watch another video tailored for drones FEA specifically). Also i worked over 12 am so I'm journalling for 23rd november on 24th.

![Fusion Screenshot](https://cdn.hackclub.com/01a216c0-80a9-7dc4-82bf-8f863c98b4ee/Screenshot%202026-11-24%20004518.png)

**Total time spent : 1.5 hours**

---

# 11/25/2026: Stress tested the frame

_Time spent: 1.5h_


Modelled the mount for FC and sensors, followed a 40 minute video to setup a Linear Stress simulation for the frame and check it's strength. Also I did some evaluation regarding it's strength in high G manouvers with accurate weight and material chosen, turned out realtive good, mainly due to the geometry. Will perform it again with actual data from in-hand parts and testings. 

![Simulation Screenshot](https://cdn.hackclub.com/01a216c0-53bc-79ee-8269-5ad07a24def5/Screenshot%202026-11-26%20010403.png)

**Total time spent : 1.5 hours**

---

# 11/27/2026: Made the BOM.csv and tested some parts with a lot of research

_Time spent: 3h_

Started the Day by researching upon the structure of drone flight mechanics, followed by a few articles on PID loops and took a look at some PID projects in action to grash an idea. Had an IMU6500 lying around so thought of testing it with an arduino but since it had unsoldered pins, it took me a lot of brain frying after writing the code (hackatime), then i ended late night by making the BOM.csv file with all the applicable sources and parts I could think of now.

![MPU6500 Test](https://cdn.hackclub.com/01a21981-94e5-7d76-8dec-67852cebe025/IMG20261127003638.jpg)

**Total time spent : 3 hours**

---

# 11/28/2026: JUST BOM on this half

_Time spent: 2h_

Really intended to start the software but had to fix the BOM with a few things I confirmed today and god i live somewhere without a single proper e-commerce site. I spent like 3 hours just in finding sources of parts that are ready to deliver and aren't charging more for delivery than the actual product. I'm gonna pick the coding in second half of the day but I've deflated the time already because even I can't believe how it took me so long and I wasn't even building something. I had to Source Parts from 2-3 different sites, and to do that I had to search through atleast 10 stores, Most either don't have the module in stock, overprice it significantly or cannot deliver to my location without air lifting it across half the country and adding a sweet 10x delivery charge.

![BOM Tabs & Research](https://cdn.hackclub.com/01a21e59-c5bf-7937-bb6e-8759349174df/IMG20261128002019.jpg)

**Total time spent : 2 hours**

---

# 11/29/2026: Assembly

_Time spent: 1h_

Couldn't spend time on this today due to my upcoming physics exam. Just made all the CAD models and assembled the drone in Fusion's assembly, also posted the file on repository to get something done and preserve streak.

![Assembled drone](https://cdn.hackclub.com/01a228a2-1b87-7116-b0d8-5f4bb98f97d1/Screenshot%202026-11-30%20001647.png)

**Total time spent : 1 hour**

---

# 11/30/2026: Worked on Schematics and electronics

_Time spent: 2.5h_

So today i did some research on the electrical and wiring part. I had some idea about the basic structure but had to read through some files and find out about electrical interference because I have no experience dealing with that. Designed the main flight circuit and added all the necessary diodes, transsitors and wiring needed to prevent esp32 from browning out and also found a good source , so i decided to take my primary structure from a proven design and add my own additions. (P.S. - AI usage was higher than usual because i had to figure out a lot of stuyff and also struggled with KiCAD symbol files)

![KiCAD Schematic](https://cdn.hackclub.com/01a22dbd-0736-7492-b4a2-38645cd6c8c5/Screenshot%202026-11-30%20235743.png)

**Total time spent : 2.5 hours**

---

# 12/01/2026: Fixed a few small things

_Time spent: 1h_

Went over everything on my phone, made a few minor touches to CAD and schematics and added couple of capacitors in BOM. I intented to fix the assmebly by adding joints but I just could not understand Fusion's requirements and have an exam tomorrow so I'll pick it up later. I also updated the finished CAD models and Schematics into the repository (Not included in Lapse, but in Hackatime). Let's get coding from tomorrow.

![KiCAD Schematics finished](https://cdn.hackclub.com/01a23326-865b-7ec0-b7ab-b2e6cb457af1/Screenshot%202026-12-02%20011738.png)

**Total time spent : 1 hour**

---

# 12/02/2026: Making the firmware

_Time spent: 2h_

So what did I do today? Let's see. I started working on the firmware. Made a platformIO file on VS code so some arduino libraries are usable and started working on the firmware by studing how communications between these parts work, then i made the config.h, and IMU files. ofc they're not finished yet. Probably I should be done with this in 3-4 days. (The time reflects what I spent on VS code and additional time i spent banging my head into the wall :)

![VS code photo](https://cdn.hackclub.com/01a2383f-ff20-755a-8545-2e3a8facee17/IMG20261203010226.jpg)

**Total time spent : 2 hours**

---

# 12/03/2026: Made significant progress on IMU firmware 

_Time spent: 2.7h_

Worked on IMU (Specifically MPU6500) communication system. Realized I was getting too heavily dependent on AI because I was struggling with structure and syntax (lack of exp), Spent over an holy hour on dRehmFlight to read it and try to understand it. Also tried to utilize proper documentation and used AI only for tasks of validating my code and ask doubts. So was finally able to design a custom structure in my own idea. Made the adequate IMU.h and IMU.cpp files to run the data flow  and implimented signal Filtering through EMA and DLPF structures to get Ready to use value for the PID loops. 

![VS code imu.cpp image](https://cdn.hackclub.com/01a23b2d-7fa9-775e-97e3-453e647f7c38/IMG20261203144045.jpg)
![VS code imu.h image](https://cdn.hackclub.com/01a23b2d-811d-7015-aad7-452b34801b5b/IMG20261203144121.jpg)

**Total time spent : 2.7 hours**

# 12/04/2026: Finished the firmware on BMP and hence the IMU as a whole

_Time spent: 3.3h_

Made the firmsware for BMP280 and completed the IMU subsystem, can work on the PID loops now. I used Adafruit's documentation to code the commands and paired it with Gemini's guidance and troubleshooting with Syntax errors, which I still make a lot of. Just today I realised I Had been working with Low level Hardware registers of these peripherals rather than existing Libraries, but I'll just keep working with these, hard but teaches way more about hexadecimal and stuff. Furthermore I adapted part of code from Adafruit's low level code and integrated it into imu.cpp for the BMP280's trimming coefficient math.

![VS code BMP code image](https://cdn.hackclub.com/01a24187-303c-7cc9-bb86-1900dda74324/IMG20261204201534.jpg)

**Total time spent : 3.3**

# 12/05/2026: Research on PID loops

_Time spent: 1.2h_

Yeah so I started thinking I will make PID loops today, but due to being busy I couldn't give much time. Furthermore whatever time i did give just still had me confused in the actual functioning of PID. I understood what P and D do, but not the I factor. So i stopped my lapse halfway, made the files and spent the whole time watch videos, researching on AI with contexts or on some article which i didn't get on PID loops and how they theoretically work, I cannot make something from PID unless I can simulate how the system works, and so I now have some idea what I actually does besides the "integrates error" bookish description.

![PID simulation](https://cdn.hackclub.com/01a2473e-9aa3-7c3f-ac94-571304c0f577/Screenshot%202026-12-05%20225224.png)

**Total time spent : 1.3 hours**

---

# 12/06/2026: Worked on PID and fixed Structural errors

_Time spent: 5.2h_

Ah damn today was Stressful. So my initial intent was to completely finish the Firmware , but what awaited me had something else in mind. So I started the day by starting with PID, I defined the appropriate functions in header file and coded them with whatever I knew in the cpp file. And I did a little work in main.cpp too, but it turns out I faced the problem that I didn't know which variable to use for calculation in PID and I realised the mismanagement I had done. So opening the Firmware folder as root (Since platformIO doesn't like when My overalll project folder is root); I found a hell ton of undescribed variables. Besides just the variables I had also misplaced files between private and public subparts of classes and used a few of them in wrong way. Majorly in IMU.cpp I had to rewrite a lot of logic around registeries and also made read and write command so I won't have to trigger the start/end transmission through wire everytime. After finally managing it I also went forward and arranged the variable names in corrrect domains so they can be used univerally with as clean header file as possible. and I also did the same with PID.cpp later on, which was shorter. I did not feel like doing a Lapse today since stopping and starting it is inconvinient, especially since I do work in smaller blocks. So I let Hackatime handle all the timing and just added a small overhead for the extra time it took me to brainstorm stuff (like ofc I'll have to think what's wrong and what to do before touching an already broken code lol) 

![imu.cpp Error list](https://cdn.hackclub.com/01a24c98-c7b9-7b12-93a0-f2200b3b1c62/IMG20261206221421.jpg)
![PID.cpp image](https://cdn.hackclub.com/01a24c98-c8e9-7214-bb9c-92750eb40486/IMG20261206233011.jpg)

To end it I took a few minutes to change appearance of my assembly model and upload it.

![Rendered Frame assembly](https://cdn.hackclub.com/01a24ca1-c2d0-77e5-aae5-2b7e9dd501db/Screenshot%202026-12-06%20234252.png)

_P.S. I decided to try compiling it once and fixed those errors too, so adding +0.2 hours_

![Compilation success](https://cdn.hackclub.com/01a24cb9-a4f9-7a9a-9b3b-2b1def7ad56c/Screenshot%202026-12-07%20002746.png)

**Total time spent : 5.2 hours**

---

# 12/07/2026: Finished up the work on main.cpp

_Time spent: 1.5h_

Everything is on Hacaktime. I finished up void loop() in main.cpp by putting in all the functions from imu.cpp and PID.cpp,  furthermore I also made some adjustments regarding a few variables that were not needed, also ran a final build test, and corrected all the errors It threw to get another success.

![List of all files](https://cdn.hackclub.com/01a24fc6-b5ca-7367-a5c6-c3047e8e7d76/Screenshot%202026-12-07%20144136.png)

**Total time spent : 1.5 hours**

---

# Funding application 🔥🗣️

_Time spent: 1.1h_

Made the README.md for project funding review. Keep in mind this is not the final README.md and will be updated before the final submission. Here are are a few things I want to declare before you start going through the file -

- Firstly, The time noted in this journal is spent making README.md, this particular entry and polishing a couple recent journals which I feel i cheaped out on when writing late at night.

- Secondly, The drone project right now is a Table top testing rig, It does not possess the required firmware to be operated wirelessly using a controller. I'm doing this because I can only Tune and validate the +/- Axes convention when I have a physical device that reponds to tilts, If i add a controlling firmware It will just force me to redo all the math with the correct coefficients and convention.

- I cannot ensure whether the built object will hover with this firmware due to the reasons given above, I might find a minor mistake in my code that prevents the drone from hovering. What I can ensure you is that the strucutre I had thought of looks like this and compiles without any errors through PlatformIO.

- A few values I have replaced with placeholders like 0/1 for the time being so I can link them to the required control and command structure later on.

- According to my Calculations, I have spent about 45-48% of my total project time on Software (Excluding this entry), While I acknowledge it is far above the 30% for forge, My point is that A drone needs a minimum viable software to be able to fly, and since I'm not simply picking libraries off the internet but making low level register firmware and custom libraries, it will inherently take more time. Additionally I ensure I will bring this down under 35-40% when I get the hardware shipped.

- I have not made a PCB board or assembly holes since I plan to experiment along with a few methods of assembly to find out the best combination of weight, strength and shock absorption. Since the frame is discardable I will only do these once I get the parts and upload them on this repository, fixing the ratio of hardware:software in the process. I might also use clay for simulated weight.

- Furthermore you might also see me listing two tools, a Soldering Iron and a Rotatory Grinder , which cost a combined **$41**, which is about ~42% of my total budget. To Justify their purchase I would like to point out that having an soldering Iron is absolute necessity for this project and I broke my previous one, which would make it impossible to assemble the device if I don't have one, As for the Grinder, My point is that ice cream sticks are cut with wood grain along their length. So sharp cuts made with a standard knife will stress the corners and split the arms longitudinally, primarily due to the battery's weight in sudden manouvers. which will reduce the life of a frame by multiple times than creating a relatively smooth fillet with a grinder. Not to mention both tools are decent quality to last me through a few few hundred of project hours before failing. So i can use them right in my next forge project "Promachus" which I'll be starting alongside without needing to buy new ones on the reason that I purchased cheap-unsuable ones earlier.

![Mosh render](https://cdn.hackclub.com/01a24ca1-c2d0-77e5-aae5-2b7e9dd501db/Screenshot%202026-12-06%20234252.png)

Dated - December 7th 2026

**Total time spent : 1.1 hours**