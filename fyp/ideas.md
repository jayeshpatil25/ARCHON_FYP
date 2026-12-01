### Agentic AI

---  
we need to think of main fields:  
* **speech to speech**: works as simple service, eg., at simple services such as ticket booking on phone or table bookings, etc,
* **large text generators**: *big context window*, can be used for research paper generations, a search engine in a big corpus, etc,
* **new type of graph**: honestly I don't think if any combination of graphs is remaining to be discovered, or it might be?
* can we find any **non-deterministic shortest path algo**?
* try thinking of other aspects for applications
---  

---  
### specific problems:
* Self-Driving Delivery Agent
* Virtual AI Tutor
* Legal Document Review Assistant
* Logistics Optimization Agent
* PII Sanitization Agent



# AI Agent Problem Statements

This document defines a set of real-world challenges intended for **AI agent research and evaluation**. Each problem describes a practical domain in which an autonomous or semi-autonomous AI agent must understand context, reason over information, make decisions, interact with users or external systems, and operate under real-world constraints.

The problems are intentionally described at a high level. They are not implementation specifications; rather, they establish the **business problem, objectives, operating environment, and key challenges** that an agent should be evaluated against.

---

## 1. Self-Driving Delivery Agent

### Problem

Last-mile delivery is a complex operational problem involving multiple deliveries, changing traffic conditions, vehicle constraints, customer availability, road conditions, and delivery deadlines.

The **Self-Driving Delivery Agent** is responsible for autonomously planning and executing deliveries from a distribution location to multiple customer destinations. The agent must continuously make decisions about routes, delivery order, vehicle operation, and responses to unexpected events while ensuring that deliveries are completed safely and within acceptable time and cost constraints.

The challenge is not simply finding the shortest route. The agent must operate in a dynamic environment where previously valid plans can become suboptimal or infeasible.

### Objectives

The agent should:

* Plan efficient routes for one or more deliveries.
* Consider delivery deadlines, priorities, and customer availability.
* Adapt its plan when traffic, road conditions, weather, or other circumstances change.
* Balance delivery time, operational cost, energy/fuel consumption, and vehicle constraints.
* Handle failed or delayed deliveries appropriately.
* Prioritize safety over delivery efficiency when the two conflict.
* Provide understandable reasoning for significant operational decisions.

### Key Challenges

* Dynamic and partially observable environments.
* Multi-objective decision making.
* Real-time replanning.
* Safety-critical decisions.
* Resource and vehicle constraints.
* Handling unexpected events.
* Balancing autonomy with human intervention.

### Evaluation Focus

The agent should be evaluated on **delivery success, safety, efficiency, adaptability, robustness, and quality of decision making under changing conditions**.

---

## 2. Virtual AI Tutor

### Problem

Traditional educational systems often provide the same material and explanations to every learner despite differences in prior knowledge, learning speed, misconceptions, and learning objectives.

The **Virtual AI Tutor** is an intelligent educational agent that interacts with learners over an extended learning session. It must understand what a learner knows, identify gaps in understanding, explain concepts appropriately, generate or select suitable exercises, and adapt its teaching strategy based on the learner's responses and progress.

The central challenge is to move beyond question answering toward **personalized and goal-oriented teaching**.

### Objectives

The agent should:

* Understand a learner's stated goals and learning objectives.
* Assess the learner's current level of understanding.
* Explain concepts at an appropriate level of difficulty.
* Identify and address misconceptions.
* Generate appropriate examples, questions, and exercises.
* Adapt the teaching strategy based on learner performance.
* Track progress across a learning session or curriculum.
* Provide useful feedback without simply revealing answers.
* Recognize when it does not have sufficient confidence to teach a concept accurately.

### Key Challenges

* Modeling learner knowledge and progress.
* Personalized instruction.
* Long-term conversational context.
* Detecting misconceptions rather than merely incorrect answers.
* Choosing appropriate difficulty levels.
* Maintaining pedagogical consistency.
* Avoiding confident but incorrect explanations.
* Balancing assistance with encouraging independent problem solving.

### Evaluation Focus

The agent should be evaluated on **learning effectiveness, personalization, correctness, pedagogical quality, adaptation to learners, and its ability to improve learner performance over time**.

---

## 3. Legal Document Review Assistant

### Problem

Legal professionals frequently need to review large collections of contracts and other legal documents to identify important clauses, obligations, risks, inconsistencies, and missing information. Manual review can be time-consuming and may become increasingly difficult as document volume grows.

The **Legal Document Review Assistant** is an AI agent that assists legal professionals by analyzing documents and surfacing information relevant to a specified review objective.

The agent is not intended to replace legal professionals. Its primary role is to **reduce the effort required to identify potentially important information while keeping human professionals in control of legal decisions**.

### Objectives

The agent should:

* Analyze legal documents in the context of a specified review task.
* Identify relevant clauses, obligations, restrictions, and potential risks.
* Extract important entities, dates, monetary values, and responsibilities.
* Detect inconsistencies or unusual provisions.
* Identify potentially missing or ambiguous information.
* Summarize important findings for legal professionals.
* Clearly distinguish extracted facts from interpretations or potential concerns.
* Provide evidence from the source document for its findings.
* Escalate uncertain or potentially significant issues for human review.

### Key Challenges

* Complex legal language and terminology.
* Long-context document analysis.
* Ambiguity in contractual language.
* Distinguishing facts from interpretations.
* High cost of false positives and false negatives.
* Maintaining traceability to source documents.
* Handling confidential information.
* Avoiding unsupported legal conclusions.

### Evaluation Focus

The agent should be evaluated on **accuracy, completeness, evidence traceability, consistency, ability to identify meaningful risks, uncertainty handling, and usefulness to legal professionals**.

The system should be judged primarily as a **decision-support tool**, rather than as an autonomous legal decision maker.

---

## 4. Logistics Optimization Agent

### Problem

Modern logistics operations involve coordinating shipments, warehouses, vehicles, inventory, delivery schedules, suppliers, and customers. Decisions that appear locally optimal can create significant downstream costs or operational problems.

The **Logistics Optimization Agent** is responsible for coordinating logistics operations and making decisions that improve overall operational performance.

Unlike a static optimization system, the agent must operate in an environment where orders arrive continuously, resources become unavailable, demand changes, and disruptions occur.

### Objectives

The agent should:

* Coordinate transportation and shipment planning.
* Assign available resources to logistics tasks.
* Optimize delivery schedules and routes.
* Consider warehouse and inventory constraints.
* Account for delivery priorities and service-level requirements.
* React to delays, cancellations, shortages, and resource failures.
* Replan operations when circumstances change.
* Balance competing objectives such as cost, delivery time, utilization, and service quality.
* Escalate decisions when available information is insufficient or constraints conflict.

### Key Challenges

* Large-scale combinatorial decision making.
* Multiple interacting constraints.
* Dynamic environments.
* Conflicting business objectives.
* Resource allocation.
* Cascading effects of operational decisions.
* Uncertainty in demand and transportation times.
* Coordination across multiple operational entities.

### Evaluation Focus

The agent should be evaluated on **operational cost, delivery performance, resource utilization, robustness to disruptions, scalability, adaptability, and the quality of trade-offs it makes between competing objectives**.

---

## 5. PII Sanitization Agent

### Problem

Organizations routinely process documents, messages, logs, datasets, and other information containing personally identifiable information (PII). Before such information can be shared, analyzed, stored, or used in downstream systems, sensitive information may need to be identified and sanitized.

The **PII Sanitization Agent** is responsible for identifying sensitive personal information within unstructured or semi-structured data and applying an appropriate sanitization policy.

The challenge is significantly broader than detecting obvious patterns such as email addresses or phone numbers. Personal information can occur in many forms and may require contextual reasoning to identify correctly.

### Objectives

The agent should:

* Identify different categories of PII within provided content.
* Detect PII expressed in both structured and natural-language forms.
* Understand contextual references to individuals.
* Apply an appropriate sanitization policy.
* Preserve non-sensitive information whenever possible.
* Maintain the usefulness and meaning of sanitized documents.
* Avoid exposing sensitive information through summaries, explanations, or intermediate outputs.
* Clearly report what categories of information were sanitized.
* Handle ambiguous cases conservatively and appropriately.

### Key Challenges

* Context-dependent PII detection.
* Multiple PII categories and formats.
* Unstructured and semi-structured data.
* Indirect identification of individuals.
* False positives versus false negatives.
* Maintaining document utility after sanitization.
* Consistent policy enforcement.
* Preventing accidental disclosure through agent outputs or logs.

### Evaluation Focus

The agent should be evaluated on **PII detection accuracy, sanitization completeness, preservation of useful information, consistency, robustness to varied input formats, and resistance to accidental information disclosure**.

Particular attention should be given to the trade-off between **privacy protection and information utility**.

---

# Common Evaluation Perspective

Although the five problems operate in different domains, they share characteristics that make them suitable for evaluating AI agents rather than simple question-answering systems.

A strong agent should demonstrate the ability to:

1. **Understand objectives**
   Translate high-level user or business goals into appropriate actions.

2. **Reason over context**
   Consider relevant information rather than making isolated decisions from individual inputs.

3. **Plan and execute**
   Determine appropriate sequences of actions rather than producing a single response.

4. **Adapt to change**
   Revise decisions when new information or unexpected events occur.

5. **Handle uncertainty**
   Recognize incomplete or ambiguous information and avoid unjustified confidence.

6. **Respect constraints**
   Balance business objectives with operational, safety, privacy, and domain-specific constraints.

7. **Know when to escalate**
   Identify situations where human intervention is preferable to autonomous action.

8. **Remain traceable**
   Where appropriate, provide sufficient evidence or reasoning for important decisions.

9. **Maintain reliability over time**
   Produce consistent behavior across long-running interactions and changing environments.

10. **Optimize for real-world outcomes**
    Evaluation should focus not only on response quality but also on whether the agent's actions produce useful, safe, and measurable outcomes.

These problem statements are intended to serve as **high-level challenge definitions**. Individual research implementations may define their own datasets, environments, tools, autonomy levels, evaluation protocols, and technical architectures.



### some thing different
claude artifacts, diagrams, cursor, DALL.E
    
