# Flowchart - Main Menu

```mermaid
flowchart TD
    A([Start]) --> B[Initialise 8 subjects]
    B --> C[Display menu]
    C --> D[/Read choice 0-7 with validation/]
    D --> E{Choice?}
    E -->|1| F[enterAllMarks]
    E -->|2| G[updateOneSubject]
    E -->|3| H[showResult]
    E -->|4| I[finalOverview]
    E -->|5| J[targetPlan]
    E -->|6| K[saveToFile]
    E -->|7| L[loadFromFile]
    E -->|0| M([Exit])
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
```

# Flowchart - Target GPA Plan

```mermaid
flowchart TD
    A([targetPlan]) --> B{All marks entered?}
    B -->|No| C[Show message] --> Z([Return])
    B -->|Yes| D[/Read target GPA 0-4/]
    D --> E[Find lowest grade band with GPA >= target]
    E --> F[For each subject: need = marks of band - mid - sessional]
    F --> G{need > final exam total?}
    G -->|Yes| H[Print NOT possible]
    G -->|No| I[Print marks needed]
    H --> J{More subjects?}
    I --> J
    J -->|Yes| F
    J -->|No| Z
```
