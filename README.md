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

## Q1a: AVL tree after inserting 40, 30, 50, 20, 60, 35, 45, 46, 41, 70

```mermaid
flowchart TD
    n40(("40<br/>BF -1"))
    n40 -->|L| n30(("30<br/>BF 0"))
    n40 -->|R| n50(("50<br/>BF 0"))
    n30 -->|L| n20(("20<br/>BF 0"))
    n30 -->|R| n35(("35<br/>BF 0"))
    n50 -->|L| n45(("45<br/>BF 0"))
    n50 -->|R| n60(("60<br/>BF -1"))
    n45 -->|L| n41(("41<br/>BF 0"))
    n45 -->|R| n46(("46<br/>BF 0"))
    n60 -->|R| n70(("70<br/>BF 0"))
```

## Q1b: AVL tree after inserting 44 (RL case, right rotate at 50 then left rotate at 40)

```mermaid
flowchart TD
    n45(("45<br/>BF 0"))
    n45 -->|L| n40(("40<br/>BF 0"))
    n45 -->|R| n50(("50<br/>BF -1"))
    n40 -->|L| n30(("30<br/>BF 0"))
    n40 -->|R| n41(("41<br/>BF -1"))
    n30 -->|L| n20(("20<br/>BF 0"))
    n30 -->|R| n35(("35<br/>BF 0"))
    n41 -->|R| n44(("44<br/>BF 0"))
    n50 -->|L| n46(("46<br/>BF 0"))
    n50 -->|R| n60(("60<br/>BF -1"))
    n60 -->|R| n70(("70<br/>BF 0"))
```