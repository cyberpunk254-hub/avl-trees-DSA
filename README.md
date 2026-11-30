# AVL Trees (Data Structures and Algorithms assignment)

## Flow diagram: inserting into an AVL tree

```mermaid
flowchart TD
    A([Start]) --> B[/"Read the key to insert"/]
    B --> C["Insert key as a BST leaf<br/>(smaller goes left, larger goes right)"]
    C --> anc

    subgraph anc ["For each ancestor, from the parent up to the root"]
        D["Update height and compute balance factor<br/>BF = left height - right height"] --> E{"Is BF between<br/>-1 and 1?"}
        E -->|Yes| F["Balanced, nothing to fix"]
        E -->|No| G{"Is BF greater<br/>than 1?"}
        G -->|"Yes (left heavy)"| H{"Is key smaller than<br/>left child's key?"}
        G -->|"No (right heavy)"| I{"Is key larger than<br/>right child's key?"}
        H -->|Yes| J["LL case:<br/>right rotate"]
        H -->|No| K["LR case:<br/>left rotate left child,<br/>then right rotate"]
        I -->|No| L["RL case:<br/>right rotate right child,<br/>then left rotate"]
        I -->|Yes| M["RR case:<br/>left rotate"]
    end

    anc --> Z([End])
```