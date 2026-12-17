# Module 3 · Inside the Rack

## Slide 1 · Inside the Rack

Module three: Inside the Rack. A rack organizes equipment into a practical physical system. You'll use its dimensions to interpret a layout, distinguish equipment roles and recognize the constraints that remain even when there are empty mounting positions.

## Slide 2 · Read a Rack Layout and Its Constraints

By the end of this module, you'll be able to distinguish rack width from vertical rack units, recognize common compute and storage arrangements, and explain why power, cooling, cabling and access shape a layout.

You'll also see how Open Rack uses a different mechanical system. This module introduces the vocabulary. The Intro to OCP courses provide the broader architecture and community context. For a deeper look at rack design, mechanical interfaces and power delivery, continue with the Open Rack course series on OCP Academy.

## Slide 3 · Rack Equipment Overview

*Original recording with English captions.*

When we talk about data centers, the server rack is where it all begins. In the same way that a standardized shipping container is a standard form factor for everything we ship in the real world, a server rack is a purpose-built standard form factor for IT equipment. The most common size is a 19-inch rack. The 19-inch rack format has been around for decades, and it remains essential in today's IT infrastructure. The term 19-inch refers to the horizontal width of the rack, specifically the distance between the mounting rails. This is the standard form factor for rack-mountable IT equipment. This standard measurements of 19 inch, which is about 48.2 centimeters, makes it possible to mount a wide variety of servers, switches, patch panels, and other IT equipment, even from different manufacturers, all in the same rack. While the width is standard, it's worth noting that the rack depth can vary on the equipment and use case. Data centers typically use deeper racks to support higher performance or dense compute gear, while shallower depths might be found in edge or telco environments. But racks don't just help with physical space. They're an essential part of organization of equipment, maintenance, airflow management, and security. By vertically stacking equipment in a rack, it helps you save space and keep things manageable. A key measurement you'll often hear is a rack unit or simply a U. One rack unit is 1.75 inches or approximately 44.45 centimeters in height. Most standard racks are 42U tall, meaning they can hold equipment that adds up to about 73.5 inches or roughly 1.87 meters in total height. IT equipment is typically labeled by its U height, like a 1U server or a 2U switch. But in the industry, we don't talk about the physical height in inches or meters unless we are shipping the equipment. Typically, we label the equipment and racks by their U height. The larger the U size, the more capability or function the equipment tends to have, but it also takes up more rack space. Racks are designed to allow for good airflow and front and rear access to all components. This makes maintenance easier and supports good cable management. Neatly routed cables not only look better, they reduce the risk of error and make the airflow more efficient. Speaking of airflow, cooling is built into the design. Equipment sucks cool air from the front and pushes warm air out the back. That's why racks are often arranged in hot and cold aisles. This separation allows facilities to better manage temperature and energy usage. Mounting equipment is done using rails along the sides of the rack. These rails have holes spaced at standard intervals, so equipment can be locked in with screws or quick-release tabs. This keeps everything secure and aligned properly. So why does standardization matter? Well, because it makes it easy to scale. Need to add another server? You know exactly how much rack space you have left and what size fits. That consistency supports both operations and future growth. Now, racks can also have doors, front and rear, that are perforated to allow for airflow, but they also provide security. In summary, a 19-inch rack may seem simple, but it plays a crucial role in the data center. It's the standardized form factor, and it's the backbone of building blocks in the data center. It ensures compatibility, it enables organization, it improves cooling, and it supports security, all while helping scale operations efficiently.

## Slide 4 · What the 19-Inch Dimension Measures

In the conventional nineteen-inch system, the nominal dimension describes the equipment front-panel width, including its mounting ears. It doesn't describe the cabinet's outside width, its depth or the distance between the centers of its mounting holes.

Those are different dimensions. The common horizontal hole-center spacing is about eighteen point three one two inches. When checking fit, use the equipment and rack drawings rather than treating every measurement as nineteen inches.

## Slide 5 · Rack Units Measure Vertical Allocation

A rack unit, written U, describes vertical allocation. One U has a pitch of 1.75 inches, or 44.45 mm. 2U and 4U reserve two and four times that vertical pitch.

Actual front panels include clearance, so their manufactured height is slightly smaller than the nominal allocation. The unit tells you how much vertical space is reserved. It doesn't tell you the equipment's compute performance, drive count, power demand or workload.

## Slide 6 · Compute Comes in Many Chassis

A chassis is the enclosure that holds the equipment. A node is a computer that can do work on its own. Two enclosures can occupy the same height in a rack and have very different contents. One might hold a single computer. The other might hold two independent nodes. You can't tell the height from the number of nodes, or the performance from the height. Check the equipment drawing and the actual processors, memory, storage and connections. A system with a graphics processing unit, or GPU, may also have different power and cooling needs.

## Slide 7 · Storage Designs Balance Access and Capacity

Storage equipment is organized around the information it must hold and how it must be accessed. NVMe, short for Non-Volatile Memory Express, defines how host software communicates with non-volatile memory. Compatible enclosures support fast access to solid-state storage. Capacity-focused servers can provide many drive positions for large datasets, backup or archives.

The illustrated layout includes a high-bay enclosure of four U or more. That is one design example, not a rule for every storage system. Compare capacity, access performance, interfaces, protection and service needs rather than choosing by height alone.

## Slide 8 · Shared Chassis and Utility Nodes Have Distinct Roles

A blade system groups replaceable compute modules within a shared chassis. Power, cooling or other supporting functions may be shared, depending on the product. That arrangement affects both density and the consequences of a shared-component problem.

A utility or management node is identified by its role: monitoring, backup coordination or another service. Its physical appearance alone doesn't establish what it controls. Read the system function and its dependencies alongside the rack position.

## Slide 9 · Equipment Choice Consumes Several Budgets

*Synchronized 3D film.*

Adding equipment changes more than the number of empty rack positions. It can increase electrical demand, heat-removal requirements and network traffic at different rates.

In this illustrative animation, the cooling allocation reaches its limit while mounting space remains available. The values explain a relationship, not a recommended rack design. The practical lesson is to identify the limiting budget before deciding that another device can be installed.

## Slide 10 · Can the Tray Slide Out for Service?

*Synchronized 3D film.*

This tray fits in the rack. Can a technician slide it out for service? Watch the blue cable as the tray moves along its rails. The cable has room to move, but a bundle from another device blocks the tray. Now look at the same rack with that bundle routed along the side. The tray can slide all the way out, and the blue cable stays connected. The space needed for that movement is part of the service envelope. Check the equipment drawing for that space, the cable routing requirements, and the intake and exhaust paths.

## Slide 11 · Physical Security Supports Serviceability

Racks can help control access to equipment, especially where several customers share a facility. Doors, access permissions, asset identification and service procedures work together to support that control.

A locked rack doesn't replace system security, monitoring or authorization for changes. People still need a safe, traceable way to perform legitimate work. Consider who can enter the area, reach each device and connect to its management interfaces, and how their work is recorded.

## Slide 12 · Two Rulers for Rack Height

Remember the power shelf and the busbar at the back of the rack? Open Rack also gives us a reason to check the mounting dimensions. The twenty-one-inch equipment space in this example is inside the frame. It tells you nothing about the outside width of the cabinet. Now look at the vertical spacing. A conventional rack unit is 44.45 mm high. An Open Unit is 48 mm. Open Rack version three describes mounting options for both spacings. Check the one actually installed, along with the connectors. The Intro to OCP series explores how these designs evolved.

## Slide 13 · What Does the Installation Drawing Need to Show?

Look at the tray again. It fits in the rack, but a bundle of cables blocks it when someone tries to slide it out. Which drawing shows the space needed for service? Look for the rail travel and the space around the extended tray. Now suppose the team also finds that the cooling is fully used and the network plug doesn't match. Moving the cables solves just one problem. The team could look for a different rack, choose different equipment or arrange an upgrade. Check all the limits before deciding.

## Slide 14 · A Rack Is More Than a Stack of Servers

Rack dimensions make equipment arrangements repeatable, but they don't determine what every device does. Front-panel width, vertical allocation and cabinet dimensions answer different questions. Compute, storage and shared-chassis designs come in many sizes.

A workable layout also respects power, cooling, cabling, service access and authorized entry. Carry those constraints together when interpreting a rack. They connect the equipment's physical arrangement to the reliable service the facility must support.

## Slide 15 · Rack Dimensions and Installation Fit

First, distinguish a rack's nominal panel width from its other dimensions. Then consider a server whose stated height fits the available rack space. Decide what that height allocation establishes and which installation checks still remain.

Use specified product dimensions and the rack's power, cooling and access constraints. Submit both questions and review the explanations before continuing.

## Slide 16 · Next: Management and Trends

Thank you for completing Inside the Rack. You can now interpret dimensions and equipment roles while keeping deployment constraints in view.

Module four connects that physical system to ownership, day-to-day management and resource efficiency. You'll consider how teams decide what to improve and how emerging technologies change those decisions.
