**Title**\
High Bandwidth Flash: Bridging SSD Capacity and HBM Performance

**Short Description**\
Decide where AI model weights and a growing KV cache belong across HBM, High Bandwidth Flash and SSDs.

**Long Description**

A model fits in working memory until its conversations grow. Use an 80 GiB memory budget to decide what to move, follow a request into flash and compare two services sharing an accelerator. The course uses the OCP HBF Architecture Specification v0.7.0.

**Overall duration: 37 minutes**

**Module 1: Why AI Needs a New Memory Layer — 10 minutes.**\
Compare HBM, HBF and SSDs. Find out why a model that fits in memory can still leave people waiting for the next word.

**Module 2: How HBF Connects Capacity to the xPU — 14 minutes.**\
Follow a read from the processor to stacked flash. Interpret speed grades, check page boundaries and work through one example of parallel access.

**Module 3: Programming HBF for AI Serving — 13 minutes.**\
Compare moving weights with moving cache entries. Test model switching and simultaneous requests, and plan for wear and write failures.
