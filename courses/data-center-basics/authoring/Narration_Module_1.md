# Module 1 · The Digital World

## Slide 1 · The Digital World

Welcome to The Digital World. Think about the last time you opened a document someone shared with you. Where was it stored? How did it reach your screen? And what kept it available while you were away? We'll start with those everyday questions and follow them back to the buildings, machines and people behind the service.

## Slide 2 · Four Questions About Data Centers

A data center is a place where computers and the systems that support them work together. In four short steps, we'll look at what a data center does, what keeps it running, how the equipment fits into a rack, and how people make it work better. You'll hear from Matty Bakkeren, who created the original course. You'll also see how a factory's AI checks the caps on bottles of juice. It's a fun example anyone can understand. Try the questions as you go, and use the feedback to check your thinking.

## Slide 3 · A First Look at Physical Infrastructure

*Original recording with English captions.*

Welcome to the data center infrastructure that keeps the digital world running. In this lesson, we'll explore the key physical components at a high level that make a data center function: power, cooling, and layout. Let's imagine a data center building and dissect the key components from the outside in. The first layers include power and cooling facilities. We'll start with power. Data centers have powerful energy systems designed to keep operations running 24/7, 365 days a year. From generators and UPSes, batteries, to distribution switchgear, the power infrastructure is a critical system that supplies energy to all the equipment in the data center. Now on to the cooling infrastructure. Chillers, condensers, and air handling units that help manage temperature and humidity on the data center floor so that the systems don't overheat or shut down. These systems don't work in isolation. Every part of the data center is connected through cables, power rails, busways, and energy management systems. They ensure that power is delivered efficiently to the rack. Then comes rack level distribution. This is where the actual compute happens, and a lot of the energy is consumed and heat is generated. Servers are arranged in enclosures where hot and cold air is separated. Cooling via localized air or liquid is constantly monitored with smart sensors and software. All of this is maintained and monitored by systems that control real-time adjustments, alarm, and automation. Think of it as the nervous center of the data center. In the next lesson, we'll go deeper into specific subsystems like power and cooling, but now you should have a bird's-eye view of how all the parts come together to create an always-on environment.

## Slide 4 · Where Does Your Laptop Get the File?

*Synchronized 3D film.*

Imagine you're at home. You click a link to open a shared document. Your laptop sends a request over the internet to a data center. Inside, a network switch directs the request to a server. The server reads the file from storage and sends it back over the internet. The document opens on your screen. Your laptop is at home. The switch, server and storage are all inside the data center. They need power to run and cooling to carry away the heat they produce. Opening a shared file is one way you use a data center. What other everyday activities connect you to one?

## Slide 5 · What Is a Data Center?

*Original recording with English captions.*

So, now that you understand how data drives the digital world, let's answer the big question. What exactly is a data center? In simple terms, a data center is a specialized facility that houses computing systems, servers, storage, and networking hardware. These systems support everything from websites and cloud services to enterprise apps, financial transactions, and even the AI models we work with. You can think of it like this. When you stream a movie, check your bank account, join a video call, you're reaching out to computers located somewhere in the world inside a data center. But a data center is much more than just a room full of computers. It's a tightly controlled environment designed to maximize uptime, performance, security, all the time being as efficient as possible. First, there's power. Servers don't just plug into the wall. Data centers use redundant power systems. They use backup generators and battery arrays to keep everything running even during outages. Then there's cooling. Servers compute a lot of information, and that generates heat, a lot of it. So data centers use air and even liquid cooling systems to cool server components and maintain ideal operating temperatures for these servers to run reliably and at full speed. Connectivity is another key layer. Data centers act as digital hubs connected to the Internet via high-speed fiber optic cables. Many of these are also carrier neutral, meaning they connect to multiple providers offering maximum connectivity options. Security is baked into every level, physical and digital. Think of biometric access, surveillance, and fire suppression physically. Firewall segmentation and threat detection are done digitally and physically. All together, these systems create an environment where critical data and applications can live safely, operate continuously, and scale as needed. But not all data centers are the same. They vary in size, purpose, and location. In fact, you can think of data centers as existing on a spectrum. Smaller ones typically serve individual businesses and enterprises, while larger ones, hyperscale facilities, support vast global cloud platforms. Some serve small regional businesses. Others, and they are called hyperscale data centers, are run by tech giants like Amazon, Google, or Microsoft, and they support global cloud services. Then there are also edge data centers. They're smaller, modular units placed closer to where the data is generated. These are vital for real-time services like IoT, 5G, and AI. Regardless of size, all data centers share the same goal, to efficiently process, store, and move massive volumes of data reliably, fast, and securely. So why does this matter? Well, while we may not see them, data centers are essential to the smooth operation of our daily digital world. Data centers are the invisible backbone of everything we do online. They allow companies to scale, innovate, and operate globally. Without data centers, the digital world simply wouldn't function. In the next chapter, we'll take a closer look inside a data center to explore the key elements in the physical infrastructure that powers it all.

## Slide 6 · Capacity Is More Than Floor Space

A data center needs several kinds of capacity. Servers process information, storage retains it, and networks move it. The facility must supply enough electrical power and remove the resulting heat. Available floor space alone doesn't tell you what equipment a site can support.

Keep power and energy separate. Kilowatts and megawatts describe the rate of electrical use or available capacity. Kilowatt hours measure energy used over time. A constant load of one kilowatt running for one hour uses one kilowatt hour. We'll use that distinction again when discussing efficiency.

## Slide 7 · Tiers Describe Infrastructure Capabilities

Uptime Institute's four Tiers describe site infrastructure capabilities. Tier one provides basic capacity. Tier two adds redundant capacity components. Tier three adds concurrent maintainability: planned work can remove a component or distribution path without interrupting operations. Tier four adds fault tolerance for an individual equipment failure or distribution interruption.

These categories don't promise a particular annual uptime percentage. They also don't replace resilient applications, network design or disciplined operations. Use the Tier description to ask what maintenance and failure the infrastructure can accommodate, then consider the service's wider requirements.

## Slide 8 · Enterprise, Colocation, Hyperscale and Edge

Think about a company that needs computers to run its business. If it operates its own data center, that's an enterprise site. If it rents space, power and cooling for its equipment, that's colocation. Hyperscale describes very large operations that can grow by adding more equipment in a repeatable way. Edge describes where a job runs, close to the people or machines that need the result. Those labels can overlap. A company could rent space in a regional data center to serve a nearby factory.

## Slide 9 · How Does a Computer Spot a Crooked Cap?

*Synchronized 3D film.*

Imagine a factory that fills bottles of juice. Some caps are straight. Others are crooked. A computer can learn the difference from many labeled pictures. That's called training. Now a camera takes a picture of a new bottle. The computer uses what it learned to spot a crooked cap. That's called inference. Training a large artificial intelligence model, or AI model, can involve many computers sharing updates. On the line, the important thing is getting the answer in time. An AI factory is a name for a computing facility designed to train or run models at scale. Special chips called accelerators work with memory, storage, networks and software. Each rack needs power and a way to remove heat. The term AI factory tells you what the computers do. The equipment might belong to one company, run in rented space, or be part of a huge computing site. Start with the job. What does it need to work well?

## Slide 10 · Can the Line Keep Running Without the Internet?

*Synchronized 3D film.*

Back on the juice line, a camera checks each bottle. A computer nearby flags a crooked cap in time to set the bottle aside before packing. Now imagine the factory loses its internet connection. Does the line have to stop? In this example, the computer still has the trained model, the pictures and power. It can keep checking bottles. The daily report can wait. When the connection returns, the factory can send the counts to a regional data center if the rules allow it and there's room to do the work. The pictures can stay at the factory. Running a task close to where it's needed is called edge computing. OCP calls this range of places the AI Computing Continuum. A job might run in a regional data center, at a company site, in a telecom facility or on the factory floor. Ask how soon you need the answer, what happens if the connection fails, what data can travel, and what the site can support.

## Slide 11 · Match the Facility to Its Role

Match each facility type to the characteristic emphasized in its definition. Treat these as useful associations, rather than categories that can never overlap. Submit a complete set of matches to continue. Correct answers aren't required, and you can use the explanations to review the relationships and try again.

## Slide 12 · Would the Nearest Site Work?

Would you pick the nearest building for the juice company's computers? A short distance can help reduce latency, the time you wait for a response. But the nearest site may have too little power or cooling. The company might also have rules about where pictures can be stored. Start by ruling out places that can't meet those needs. Then compare the connections, risks such as flooding, water availability and costs at the remaining sites.

## Slide 13 · Regional Hubs Serve Different Needs

Data centers often cluster where many networks meet. Examples include Ashburn, São Paulo, Frankfurt, Johannesburg, Singapore and Sydney. Pick any one of these regions and imagine several factories nearby. Could one regional site handle their daily reports? It might, if the factories can share the counts and the site has room for the work. A telecom company may also offer computing closer to a factory. For a decision needed in a fraction of a second, you'd still need to measure the full response time.

## Slide 14 · Remote Sites Have a Different Tradeoff

Remote research creates a different location problem. At a station such as McMurdo in Antarctica, instruments and researchers need local computing and data handling far from the usual network hubs.

Processing some information locally can reduce dependence on a distant connection. Information may still need to be stored, transferred or backed up elsewhere. The lesson is to place the needed capability where the activity occurs, while planning for limited connectivity, maintenance access and logistics. A remote installation doesn't need to resemble a large commercial campus to perform an important role.

## Slide 15 · Fiber Connects Facilities and Users

Data centers connect through physical networks. Terrestrial fiber links buildings and regions; submarine fiber links land networks across oceans. Local access networks complete the connection to businesses, devices and users.

Satellite systems can provide connectivity or an alternate path where geography and infrastructure make other options difficult. Their performance depends on the system and location, so avoid assuming one fixed delay or bandwidth for every satellite connection. The map illustrates how many networks depend on shared physical routes. It isn't a current inventory of every cable or connection.

## Slide 16 · Redundancy Must Survive the Same Failure

Two connections can still share one point of failure. Imagine separate network services that pass through the same trench. A single excavation could damage both. Extra equipment is useful only when it addresses the failure you're trying to withstand.

Resilience combines appropriate separation with ways to continue or recover service. That may include alternate routes, replicated systems and tested recovery procedures. Backups support recovery, but they don't automatically provide uninterrupted service. Ask what event could affect the paths or systems together, and what the service would do next.

## Slide 17 · Cloud Is a Service Model Built on Facilities

Cloud computing is a way to provide resources as an on-demand service. Users can obtain shared computing capabilities that can be provisioned and released with little manual intervention. The service still relies on physical equipment and facilities.

A cloud can be private to one organization, public, or connected with other cloud environments. It doesn't have to span many data centers, and a private cloud doesn't have to be reached through the public internet. When comparing options, separate the service model from the facility and check which availability features the particular service provides.

## Slide 18 · What Connects the Digital World

Think back to the document and the juice bottles. Both services rely on real computers. The document can come from a distant data center. A package on a moving belt needs a decision before it passes a certain point. That's why the factory keeps its bottle checks nearby. Its daily report can wait. When you hear a label like cloud, edge or AI factory, ask what job is being done, where it runs, and which connections it needs. Next we'll follow the power going in and the heat coming out.

## Slide 19 · Data Centers and the Factory Floor

Think back to opening a shared file. What job does the data center do? Choose one answer. Then imagine the juice factory loses its internet connection. Select every task the team can still do on site. Submit each answer to see the explanation.

## Slide 20 · Data Center Physical Infrastructure

Thank you for completing The Digital World. You can now connect digital services to their physical foundations and distinguish facility characteristics from cloud services.

Module two examines how power delivery, cooling and physical layout support the equipment. You'll follow those systems together, because a working service depends on the whole chain.
