# Docebo category and catalog registry

<!-- Generated from docebo-registry.json with scripts/render-docebo-registry.py. -->

Verified against OCP Academy on 2026-11-30. The snapshot covers 54 courses, 11 assigned categories, 11 catalogs, and 161 direct course-to-catalog assignments. The archived-course endpoint returned 0 records.

Docebo gives a course one category in the category tree and can assign it directly to multiple catalogs. Category IDs and catalog IDs have separate namespaces. A course without direct catalog membership can still appear through a learning plan.

Update the [JSON registry](docebo-registry.json) after verifying a change in Docebo. Regenerate this page with `python3 scripts/render-docebo-registry.py` and use `--check` to verify it. See the [LMS catalog index](README.md) for learner-facing course descriptions.

## Category hierarchy

| Category ID | Parent ID | Path | Direct courses |
| --- | --- | --- | --- |
| 1 | — | All | 0 |
| 2 | 1 | All › DC Technologies | 7 |
| 3 | 1 | All › OCP Orientation | 8 |
| 4 | 2 | All › DC Technologies › Cooling | 6 |
| 5 | 2 | All › DC Technologies › AI-Focused | 4 |
| 6 | 2 | All › DC Technologies › Security | 2 |
| 7 | 2 | All › DC Technologies › Facilities | 3 |
| 8 | 2 | All › DC Technologies › Rack | 2 |
| 9 | 2 | All › DC Technologies › Power | 5 |
| 10 | 2 | All › DC Technologies › Networking | 10 |
| 11 | 2 | All › DC Technologies › Chiplets and Packaging | 2 |
| 12 | 2 | All › DC Technologies › Networking Optical-focused | 5 |

## Catalogs

| Catalog ID | Docebo catalog | Code | Direct courses | Learning plans |
| --- | --- | --- | --- | --- |
| 2 | OCP Staff Training | ocp-catalog-staff-internal | 0 | 0 |
| 3 | OCP Data Center Technologies | ocp-catalog-tech-dc | 38 | 1 |
| 5 | OCP Community Orientation | ocp-catalog-community | 8 | 0 |
| 6 | OCP AI Courses | — | 0 | 0 |
| 7 | OCP学習用日本語訳 - OCP Learning Japanese Translations | ocp-jp-translations | 18 | 0 |
| 8 | OCP 학습용 한국어 번역 - OCP Learning Korean Translations | ocp-korean-translations | 17 | 0 |
| 9 | OCP 学习资料——中文（简体）译本 - OCP Learning Chinese (Simplified) Translations | ocp-chinese-translations | 16 | 0 |
| 10 | Traduções de Materiais de Aprendizagem OCP para Português - OCP Learning Portuguese (BR) Translations | ocp-portuguese-translations | 16 | 0 |
| 11 | Traducciones de OCP Learning al español - OCP Learning Spanish (LATAM) Translations | ocp-spanish-latam-translations | 16 | 0 |
| 12 | Bản dịch tiếng Việt của OCP Learning - OCP Learning Vietnamese Translations | ocp-viet-translations | 16 | 0 |
| 13 | OCP學習中文（繁體）翻譯 - Learning Chinese (Traditional) Translations | ocp-chinese-traditional-translations | 16 | 0 |

## Course assignments

| Course ID | Docebo course | Category path | Direct catalog IDs | GitHub source |
| --- | --- | --- | --- | --- |
| [2](https://academy.opencompute.org/course/edit/2) | OCP's Volunteer Leadership Guide | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [ocp-volunteer-leadership-guide](../../courses/ocp-orientation/ocp-volunteer-leadership-guide/course.json) |
| [12](https://academy.opencompute.org/course/edit/12) | Low Embodied Carbon (LEC) Concrete Module 1: Introduction | All › DC Technologies › Facilities | None | No matching source |
| [14](https://academy.opencompute.org/course/edit/14) | Introduction to the OCP Solution Provider Program | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [introduction-to-the-ocp-solution-provider-program](../../courses/ocp-orientation/introduction-to-the-ocp-solution-provider-program/course.json) |
| [25](https://academy.opencompute.org/course/edit/25) | OCP Ready™ Data Center Recognition Program | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [ocp-ready-data-center-recognition-program](../../courses/ocp-orientation/ocp-ready-data-center-recognition-program/course.json) |
| [26](https://academy.opencompute.org/course/edit/26) | OCP Contribution Process | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [ocp-contribution-process](../../courses/ocp-orientation/ocp-contribution-process/course.json) |
| [27](https://academy.opencompute.org/course/edit/27) | OCP S.A.F.E.: Product Security Reviews and S.O.L.I.D. Requirements | All › DC Technologies › Security | 3 | [ocp-safe-product-security](../../courses/ocp-safe-product-security/course.json) |
| [28](https://academy.opencompute.org/course/edit/28) | Understanding and Procuring Open Technologies and Products | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [understanding-and-procuring-open-technologies-and-products](../../courses/ocp-orientation/understanding-and-procuring-open-technologies-and-products/course.json) |
| [39](https://academy.opencompute.org/course/edit/39) | Low Embodied Carbon (LEC) Concrete Module 2: Constituent Materials | All › DC Technologies › Facilities | None | No matching source |
| [40](https://academy.opencompute.org/course/edit/40) | OCP NIC 3.0 Technical Overview | All › DC Technologies | 3 | [ocp-nic-3-0-technical-overview](../../courses/ocp-nic-3-0-technical-overview/course.json) |
| [45](https://academy.opencompute.org/course/edit/45) | Multipath Reliable Connection (MRC) Technical Overview | All › DC Technologies › Networking | 3 | [multipath-reliable-connection-mrc](../../courses/multipath-reliable-connection-mrc/course.json) |
| [46](https://academy.opencompute.org/course/edit/46) | OCP ESUN - Ethernet for Scale-up Networks | All › DC Technologies › Networking | 3, 7, 8, 9, 10, 11, 12, 13 | [ocp-esun-ethernet-for-scale-up-networks](../../courses/ocp-esun-ethernet-for-scale-up-networks/course.json) |
| [47](https://academy.opencompute.org/course/edit/47) | OCP MHS Modular Plug-and-Play (M-PNP) | All › DC Technologies | 3 | [ocp-mhs-modular-plug-and-play-m-pnp](../../courses/ocp-mhs-modular-plug-and-play-m-pnp/course.json) |
| [48](https://academy.opencompute.org/course/edit/48) | OCP Project Deschutes: Coolant Distribution Unit (CDU) v1.0 | All › DC Technologies › Cooling | 3, 7, 8, 9, 10, 11, 12, 13 | [project-deschutes-cdu-specification-v1-0](../../courses/project-deschutes-cdu-specification-v1-0/course.json) |
| [49](https://academy.opencompute.org/course/edit/49) | OCP Mt. Diablo: Disaggregated Power for High-Density AI Racks | All › DC Technologies › Power | 3, 7, 8, 9, 10, 11, 12, 13 | [diablo-400-disaggregated-power-for-high-density-ai-racks](../../courses/diablo-400-disaggregated-power-for-high-density-ai-racks/course.json) |
| [50](https://academy.opencompute.org/course/edit/50) | OCP Ready Requirements for Energy Storage Systems | All › DC Technologies › Power | 3, 7, 8, 9, 10, 11, 12, 13 | [ocp-ready-requirements-for-energy-storage-systems](../../courses/ocp-ready-requirements-for-energy-storage-systems/course.json) |
| [51](https://academy.opencompute.org/course/edit/51) | Integrating Quantum Processing Units into Data Center Infrastructure | All › DC Technologies | 3 | [integrating-quantum-processing-units-into-data-center-infrastructure](../../courses/integrating-quantum-processing-units-into-data-center-infrastructure/course.json) |
| [52](https://academy.opencompute.org/course/edit/52) | Cooling Fluids in Direct Liquid Cooling (DLC) | All › DC Technologies › Cooling | 3, 7, 8, 9, 10, 11, 12, 13 | [cooling-fluids-in-direct-liquid-cooling](../../courses/cooling-fluids-in-direct-liquid-cooling/course.json) |
| [53](https://academy.opencompute.org/course/edit/53) | Two-Phase Direct Liquid Cooling Efficiencies and Fluids | All › DC Technologies › Cooling | 3 | [two-phase-direct-liquid-cooling-efficiencies-and-fluids](../../courses/two-phase-direct-liquid-cooling-efficiencies-and-fluids/course.json) |
| [54](https://academy.opencompute.org/course/edit/54) | Introduction to Emerging Optical Technologies | All › DC Technologies › Networking Optical-focused | 3, 7, 8, 9, 10, 11, 12, 13 | [introduction-to-emerging-optical-technologies](../../courses/introduction-to-emerging-optical-technologies/course.json) |
| [55](https://academy.opencompute.org/course/edit/55) | Enhanced Telemetry Optics | All › DC Technologies › Networking Optical-focused | 3, 7, 8, 9, 10, 11, 12, 13 | [enhanced-telemetry-optics](../../courses/enhanced-telemetry-optics/course.json) |
| [58](https://academy.opencompute.org/course/edit/58) | AI Computing Continuum (AICC): Extending AI Beyond the Hyperscale Data Center | All › DC Technologies › AI-Focused | 3, 7 | [ai-computing-continuum](../../courses/ai-computing-continuum/course.json) |
| [59](https://academy.opencompute.org/course/edit/59) | OCP Solid State Transformers: From Medium Voltage to 800 VDC | All › DC Technologies › Power | 3 | [ocp-solid-state-transformers](../../courses/ocp-solid-state-transformers/course.json) |
| [60](https://academy.opencompute.org/course/edit/60) | High Bandwidth Flash (HBF): Bridging SSD Capacity and HBM Performance | All › DC Technologies | 3, 8 | [high-bandwidth-flash](../../courses/high-bandwidth-flash/course.json) |
| [66](https://academy.opencompute.org/course/edit/66) | Short-Reach Optical Interconnects (SROI) for AI Scale-Up Fabrics | All › DC Technologies › Networking Optical-focused | 3 | [short-reach-optical-interconnects-sroi-for-ai-scale-up-fabrics](../../courses/short-reach-optical-interconnects-sroi-for-ai-scale-up-fabrics/course.json) |
| [67](https://academy.opencompute.org/course/edit/67) | How to Build Your Brand in the OCP Community | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [build-your-brand-in-the-ocp-community](../../courses/build-your-brand-in-the-ocp-community/course.json) |
| [68](https://academy.opencompute.org/course/edit/68) | OCP L.O.C.K.: Secure Key Management for Self-Encrypting Storage | All › DC Technologies › Security | 3 | [ocp-lock-secure-key-management-for-self-encrypting-storage](../../courses/ocp-lock-secure-key-management-for-self-encrypting-storage/course.json) |
| [69](https://academy.opencompute.org/course/edit/69) | Open Data Center for AI: Applying The Specification | All › DC Technologies › Facilities | 3 | [open-data-center-for-ai](../../courses/open-data-center-for-ai/course.json) |
| [76](https://academy.opencompute.org/course/edit/76) | Grid Disturbance Performance for Hyperscale Data Centers | All › DC Technologies › Power | 3 | [grid-disturbance-performance](../../courses/grid-disturbance-performance/course.json) |
| [77](https://academy.opencompute.org/course/edit/77) | LVDC Power Distribution for Data Centers | All › DC Technologies › Power | 3 | [lvdc-power-distribution-for-data-centers](../../courses/lvdc-power-distribution-for-data-centers/course.json) |
| [78](https://academy.opencompute.org/course/edit/78) | OCP Project Brazos: Liquid Cooling in Air-Cooled Data Centers | All › DC Technologies › Cooling | 3 | [ocp-project-brazos-liquid-to-air-cooling](../../courses/ocp-project-brazos-liquid-to-air-cooling/course.json) |
| [79](https://academy.opencompute.org/course/edit/79) | Fast Optical Circuit Switching for Dynamic AI Fabrics | All › DC Technologies › Networking Optical-focused | 3 | [fast-optical-circuit-switching-for-dynamic-ai-fabrics](../../courses/fast-optical-circuit-switching-for-dynamic-ai-fabrics/course.json) |
| [80](https://academy.opencompute.org/course/edit/80) | Introduction to OCS | All › DC Technologies › Networking | None | [optical-circuit-switching-for-ai-and-hyperscale-data-centers](../../courses/optical-circuit-switching-for-ai-and-hyperscale-data-centers/course.json), module 1 |
| [81](https://academy.opencompute.org/course/edit/81) | The OCS Technology Landscape | All › DC Technologies › Networking | None | [optical-circuit-switching-for-ai-and-hyperscale-data-centers](../../courses/optical-circuit-switching-for-ai-and-hyperscale-data-centers/course.json), module 2 |
| [82](https://academy.opencompute.org/course/edit/82) | OCS in Action: Current AI Datacenter Deployments | All › DC Technologies › Networking | None | [optical-circuit-switching-for-ai-and-hyperscale-data-centers](../../courses/optical-circuit-switching-for-ai-and-hyperscale-data-centers/course.json), module 3 |
| [83](https://academy.opencompute.org/course/edit/83) | Emerging OCS Use Cases | All › DC Technologies › Networking | None | [optical-circuit-switching-for-ai-and-hyperscale-data-centers](../../courses/optical-circuit-switching-for-ai-and-hyperscale-data-centers/course.json), module 4 |
| [84](https://academy.opencompute.org/course/edit/84) | What’s Next for the OCS Ecosystem? | All › DC Technologies › Networking | None | [optical-circuit-switching-for-ai-and-hyperscale-data-centers](../../courses/optical-circuit-switching-for-ai-and-hyperscale-data-centers/course.json), module 5 |
| [85](https://academy.opencompute.org/course/edit/85) | SUE-T: Ethernet Transport for XPU Scale-Up Systems | All › DC Technologies › Networking | 3 | [sue-t-ethernet-transport-for-xpu-scale-up-systems](../../courses/sue-t-ethernet-transport-for-xpu-scale-up-systems/course.json) |
| [86](https://academy.opencompute.org/course/edit/86) | Thermal Boundaries in AI Infrastructure | All › DC Technologies › Cooling | 3 | [thermal-boundaries-in-ai-infrastructure](../../courses/thermal-boundaries-in-ai-infrastructure/course.json) |
| [87](https://academy.opencompute.org/course/edit/87) | NVIDIA MGX 1.2 Rack and Tray Interfaces | All › DC Technologies › Rack | 3 | [nvidia-mgx-1-2-rack-and-tray-interfaces](../../courses/nvidia-mgx-1-2-rack-and-tray-interfaces/course.json) |
| [88](https://academy.opencompute.org/course/edit/88) | Open Chiplet Economy: Business and Technology of Chiplet-based Systems | All › DC Technologies › Chiplets and Packaging | 3, 7 | [open-chiplet-economy](../../courses/open-chiplet-economy/course.json) |
| [89](https://academy.opencompute.org/course/edit/89) | FCSA: Architecting Interoperable Chiplet Systems | All › DC Technologies › Chiplets and Packaging | 3 | [fcsa-architecting-interoperable-chiplet-systems](../../courses/fcsa-architecting-interoperable-chiplet-systems/course.json) |
| [90](https://academy.opencompute.org/course/edit/90) | Data Center Basics: From Digital Services to Physical Infrastructure | All › DC Technologies | 3, 7, 8, 9, 10, 11, 12, 13 | [data-center-basics](../../courses/data-center-basics/course.json) |
| [91](https://academy.opencompute.org/course/edit/91) | Introduction to Liquid Cooling | All › DC Technologies › Cooling | 3 | [introduction-to-liquid-cooling](../../courses/introduction-to-liquid-cooling/course.json) |
| [92](https://academy.opencompute.org/course/edit/92) | Open Systems for AI | All › DC Technologies › AI-Focused | 3 | [open-systems-for-ai](../../courses/open-systems-for-ai/course.json) |
| [93](https://academy.opencompute.org/course/edit/93) | Open Cluster Designs for AI | All › DC Technologies › AI-Focused | 3 | [open-cluster-designs-for-ai](../../courses/open-cluster-designs-for-ai/course.json) |
| [94](https://academy.opencompute.org/course/edit/94) | Distributed AI Infrastructure | All › DC Technologies › AI-Focused | 3 | [distributed-ai-infrastructure](../../courses/distributed-ai-infrastructure/course.json) |
| [95](https://academy.opencompute.org/course/edit/95) | Open Rack: Architecture, Power, Cooling and Deployment | All › DC Technologies › Rack | 3, 7, 8, 9, 10, 11, 12, 13 | [open-rack-architecture-power-cooling-deployment](../../courses/open-rack-architecture-power-cooling-deployment/course.json) |
| [96](https://academy.opencompute.org/course/edit/96) | Introduction to the Open Compute Project | All › OCP Orientation | 5, 7, 8, 9, 10, 11, 12, 13 | [intro-to-ocp](../../courses/intro-to-ocp/course.json) |
| [97](https://academy.opencompute.org/course/edit/97) | Optical Circuit Switching for AI and Hyperscale Data Centers | All › DC Technologies › Networking Optical-focused | 3 | [optical-circuit-switching-for-ai-and-hyperscale-data-centers](../../courses/optical-circuit-switching-for-ai-and-hyperscale-data-centers/course.json) |
| [98](https://academy.opencompute.org/course/edit/98) | Near Data Computing: Frameworks and Open Design Questions (Beta) | All › DC Technologies | None | [near-data-computing-frameworks](../../courses/near-data-computing-frameworks/course.json) |
| [99](https://academy.opencompute.org/course/edit/99) | Falcon Transport | All › DC Technologies › Networking | 3 | [falcon-transport](../../courses/falcon-transport/course.json) |
| [100](https://academy.opencompute.org/course/edit/100) | AI Native Edge-MHS: Architecture and Integration Review | All › DC Technologies | 3 | [ai-native-edge-mhs-architecture-and-integration-review](../../courses/ai-native-edge-mhs-architecture-and-integration-review/course.json) |
| [101](https://academy.opencompute.org/course/edit/101) | OCP Market Impact: What We’re Building in 2027 | All › OCP Orientation | 5 | [ocp-market-impact-2027](../../courses/ocp-orientation/ocp-market-impact-2027/course.json) |
| [102](https://academy.opencompute.org/course/edit/102) | Meta IceCube: Anatomy of a 102.4 Tb/s Ethernet Switch | All › DC Technologies › Networking | 3 | [meta-icecube](../../courses/meta-icecube/course.json) |

## Learning plans assigned to catalogs

| Plan ID | Docebo learning plan | Catalog IDs |
| --- | --- | --- |
| 2 | Low-Embodied Carbon "Green" Concrete for Data Center Facilities | 3 |

## Verification

Course and category reads use the Docebo Course API. Catalog lists and membership reads use the Catalog Management API. The category tree includes the branches used by the audited courses. The learning plan list covers direct assignments to the audited catalogs.
