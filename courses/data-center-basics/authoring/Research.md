# Evidence behind the English lessons

Reviewed 16 December 2026. The bottling line, cooling alert, service deadlines and rack load examples are teaching scenarios. The cited installations are independent examples. None is presented as the factory shown in the film or as evidence of OCP certification.

## Module 1 · From a picture to a decision

**Slides 9–10.** A camera really can check how a cap sits on a juice bottle. The [bottling-line case report](https://www.instrumentation.co.za/news.aspx?pklnewsid=25786) documents that inspection task. It does not establish that AI is needed. A conventional vision system can solve some checks. The lesson imagines a model trained on many labeled pictures to make the distinction between learning a task and using the result easy to see.

For a real example of training and use in different places, [Siemens describes electronics production in Amberg](https://references.siemens.com/en/reference/siemens-ag?id=RMW659284bf-7eb0-4686-8a01-1e40a2866b14_1696503065533). Training takes place in the cloud and a model runs on industrial edge equipment. The course invents a connection failure to explore which parts of a service can keep working. It assumes the model and the required equipment are local. Another computer already has yesterday’s approved counts. A model that needs a remote resource before each decision could behave differently.

A large training job can involve machines exchanging updates. [PyTorch’s distributed training example](https://docs.pytorch.org/tutorials/intermediate/ddp_tutorial.html) and [OCP’s Open Cluster Designs for AI](https://www.opencompute.org/documents/white-paper-open-cluster-designs-for-ai-final-14-january-2026-pdf/#page=9) provide technical background. Training and inference can each happen in more than one setting.

**Slides 10, 12–13 and Module 4 slide 16.** [OCP’s AI Computing Continuum project](https://www.opencompute.org/projects/aicc/) covers regional colocation, on-premises enterprise, telecom and industrial settings. These categories overlap. The four locations shown on screen are choices. A request need not travel through each one. The [AICC Academy course](https://academy.opencompute.org/learn/courses/58/ai-computing-continuum-aicc-extending-ai-beyond-the-hyperscale-data-center) develops the architecture in more detail.

## Module 2 · Follow the electricity and heat

**Slides 6–7.** The power transfer is one example. Stored energy supports the load through the UPS while the generator becomes ready. Transfer durations vary. In the [Open Rack v3 power shelf design](https://www.opencompute.org/documents/ocp-open-rack-v3-power-shelf-rev-1-0-1-pdf/#page=6), the shelf converts AC to DC and the busbar distributes DC. Other servers accept AC at their own power supplies. In the film’s voltage comparison, power and conductor resistance stay fixed. Doubling DC voltage halves current. Resistive loss is proportional to the square of current, so it falls to one quarter. This calculation concerns that conductor alone.

**Slides 9–11.** Both room cooling units receive return air and provide supply air. In common designs the CRAC transfers heat to a refrigerant and the CRAH transfers it to chilled water. See [Berkeley Lab on room units and temperature measurements](https://datacenters.lbl.gov/sites/default/files/FINAL%20Thermal%20Guidelines%20and%20Temp%20Measurements%209-15-2020.pdf#page=16) and [air bypass and recirculation](https://datacenters.lbl.gov/sites/default/files/USER%20GUIDE%20FOR%20IMPLEMENTING%20ECBC_v9.2_06_May%202021_0.pdf#page=17). The [Open Data Center for AI course](https://academy.opencompute.org/learn/courses/69/open-data-center-for-ai-applying-the-specification/) explores the Redmond hot-aisle example.

**Slide 14.** A heat exchanger can transfer heat between separate liquid circuits. In the alternative shown, heat is released into room air and the room cooling system must still remove it. See [OCP’s advanced cooling connection guidance](https://www.opencompute.org/documents/ocp-acs-connection-guidance-acf-wp-05032022-pdf/#page=4) and [Project Brazos](https://academy.opencompute.org/learn/courses/78/ocp-project-brazos-liquid-cooling-in-air-cooled-data-centers).

## Module 3 · A drawing is more than a space count

**Slide 2.** The [Open Rack course](https://academy.opencompute.org/learn/courses/95/open-rack-architecture-power-cooling-and-deployment/lessons) covers rack design, power delivery, cooling and deployment.

**Slides 3–5 and 12.** The original recording uses the wrong unit. The caption below the video gives 44.45 mm for the 1.75-inch pitch of 1U. An OpenU has a 48 mm pitch. The [Open Rack v3 base specification](https://www.opencompute.org/documents/open-rack-base-specification-version-3-rev1-1-030524-pdf/#page=10) shows the equipment space and vertical allocation. Check the actual rack and equipment drawings before planning an installation.

**Slides 9–10 and 13.** The cooling allocation, cables and tray travel in the films are illustrative. The stopped lift demonstrates why an empty mounting position alone cannot establish capacity. A verified drawing should include access for service, cable movement and the intended intake and exhaust paths.

## Module 4 · Read the number in context

**Slides 8 and 19.** The readings in rack B and job limits are invented for this exercise. The inlet moves from 22 to 29 °C and returns to 22 °C after an approved change. Compare the same sensor location at 60 reports per minute. The slowest job changes from 1.7 to 1.8 seconds. Both are within this example’s two-second limit. Neither the 25 °C upper limit nor the deadline is a general standard. The result alone tells us nothing about energy savings.

**Slides 9–11.** [The Green Grid defines PUE](https://www.thegreengrid.org/node/372) using total facility energy divided by IT energy. In the example, 1,200 ÷ 1,000 = 1.20 and 1,000 ÷ 800 = 1.25. The work and measurement periods are comparable. The service uses 200 fewer energy units even as PUE rises.

**Slide 15.** [The IEA’s 2026 energy and AI report](https://www.iea.org/reports/key-questions-on-energy-and-ai/executive-summary) distinguishes the 2025 estimate of 485 TWh from a projection of about 950 TWh in 2030. The figures describe energy over time.

**Slide 17.** [Open Data Center Specification v1.0, pages 8–11](https://www.opencompute.org/wp-content/uploads/2026/12/Open-Data-Center-Specification-V1.0.0-FINAL.pdf#page=9) gives a high-density design example for 2027–28. The blended average of 25 kW per foot and local peak of 350 kW per foot both refer to row length. The peak is allocated as 335 for liquid and 15 for air. These are design figures for that example. They should never be quoted as typical rack power. The 800 V DC approach is presented as a developing option. [OCP’s ecosystem overview](https://www.opencompute.org/news/realizing-the-ocp-open-data-center-ecosystem-vision/) connects chips, infrastructure and the grid.

**Slide 18.** [Deutsche Telekom’s Munich announcement](https://www.telekom.com/en/newsroom/latest-updates/media-information/2026/11/ai-demand-rises-deutsche-telekom-expands-ai-factory-in-munich) distinguishes the February 2026 opening from the November announcement of expansion to 20 MW. [Telefónica’s Spanish edge announcement](https://www.telefonica.com/en/communication-room/press-room/telefonica-activates-edge-commercial-services-empower-businesses-spain/) separates 17 planned sites, 12 installed and five offering commercial service at the time. These are dated operator reports. Check present availability with the operator before making a deployment decision.

**Slides 23–24.** The [Introduction to the Open Compute Project course](https://academy.opencompute.org/learn/courses/96/introduction-to-the-open-compute-project/lessons) is the primary next step.
