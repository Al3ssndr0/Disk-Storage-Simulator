I made this project in 2024.

The objective was to simulate how the hard disk storages data.

A hard disk drive (HDD) stores data magnetically on rapidly spinning platters coated with magnetic material, using tiny read/write heads on an 
actuator arm to magnetize microscopic sections (0s and 1s). The heads "float" just above the platter, reading these magnetic polarities (North/South) or 
changing them to write data, which is organized in tracks and sectors, allowing for non-volatile, long-term digital storage. 

The teacher was going to give us a csv with a lot of data and the program should be able to write and read the data storaged.

But it also had to reserve the space of data (bytes) necessary for each type of information (integers 4 bytes, floats 4 bytes, doubles 8 bytes, strings, booleans 4 bytes).

So I came up with the idea of making it with POO in C++

I created a class for the HDD in which I had the class for the Platters, inside of each Platter is the Tracks and inside of them are the Sections.

The constructor for the HDD Sim allowed me to declare the number of Plates, Tracks and Sections the Disk will have.

The most difficult part of this project happenned when some data did not fit into a track, so it had to have a pointer which had the address to the next Track,
so the Disk could know that the data is incomplete and it continues in the next track. This way the data could be read propperly.

P.D. It also has an visual interface made by a co-worker in this project but it never really worked that well so at the end we only used the terminal.
