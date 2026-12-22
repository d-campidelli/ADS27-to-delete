# Treaps

**Group 18**: *Dante Campidelli, Silvia Ianni, Filippo Nassini*

## 1. Historical Reconstruction

### 1.1 The problem: storing and retrieving ordered data

Many computer programs manage a collection of items that changes over time. A university registry, for example, must find the record of a given student, add new students, and remove those who have left. To make this possible, each item is identified by a unique value, called its *key*, such as the student number. A structure that supports these three operations is commonly called a *dictionary*. The problem is how to arrange the items in memory so that all three operations are fast.
 
The simplest solution is to keep the items in an array, sorted by key. Searching becomes then very efficient. The desired key is compared with the one in the middle of the array, half of the items are discarded, and the process is repeated on the remaining half. This method, known as *binary search*, requires about $\log_2 n$ comparisons for $n$ items, which means about 20 comparisons for one million items. Updates, however, are slow. Since the items occupy consecutive positions, inserting or deleting one of them requires moving about $n/2$ others on average [3].
 
This cost can be avoided with a linked list, in which each item stores a pointer to the next one. The items no longer need to occupy consecutive positions, so an insertion or deletion only requires changing a few pointers once the correct position is known. The advantage of the array is lost, however. It is no longer possible to jump directly to the middle, so the list must be examined one item at a time, and the search time becomes proportional to $n$.
 
Each solution is therefore efficient precisely where the other is not. What is needed is a structure that can be searched as quickly as a sorted array and modified as easily as a linked list. This need led Hibbard, in 1962, to study the *binary search tree* [3].

### 1.2 Binary search trees (BST)

A binary search tree combines the two ideas described above. As in a linked list, the items are stored in separate *nodes* connected by pointers. Each node, however, has up to two successors, called its left and right *children*, instead of one. The first node is called the *root*, and a node without children is called a *leaf*. Each child, together with all the nodes below it, forms a smaller tree called a *subtree*.
 
The nodes are arranged according to a single rule: for every node, all the keys in its left subtree are smaller than its own key, and all the keys in its right subtree are larger [4, Ch. 12]. This rule makes it possible to search the tree in a way that resembles binary search. The desired key is compared with the key of the root. If it is smaller, the search continues in the left subtree; if it is larger, it continues in the right subtree. Each comparison thus excludes an entire part of the tree.
 
The same procedure is used to insert a new item. The search is followed until it reaches an empty position, and the item is attached there as a leaf. No other item has to be moved.
 
In both cases, the cost depends on the number of nodes visited along the path from the root. For a given node, this number is called its *depth*, so that the root has depth 1. A binary search tree is therefore efficient only if its nodes have small depth. Whether this condition is satisfied depends on the shape of the tree.

### 1.3 The central difficulty: imbalance

The shape of a binary search tree is determined by the order in which the items are inserted. The following trees contain the same five keys, inserted in two different orders:
 
```text
Inserted in the order 1, 2, 3, 4, 5      Inserted in the order 4, 2, 5, 1, 3
 
1                                                4
 \                                              / \
  2                                            2   5
   \                                          / \
    3                                        1   3
     \
      4
       \
        5
```
 
In the tree on the right, every key can be found with at most three comparisons. In the tree on the left, each new key was larger than all the previous ones and was therefore attached to the right of the last node. The result is equivalent to a linked list: finding key 5 requires five comparisons and, in general, the search time is again proportional to $n$. The tree has lost the advantage for which it was introduced.
 
It is then natural to ask how often such unfavourable shapes occur. If the keys are inserted in random order, the answer is reassuring: a search requires on average about $1.4\log_2 n$ comparisons, only about 40% more than binary search in a sorted array [3]. In practice, however, a random order cannot be taken for granted, for two reasons. First, real data often contain long sequences of keys that are already sorted, which produce long chains similar to the one shown above [5]. Second, even a tree built in random order may not remain random. The standard deletion procedure, also due to Hibbard, does not preserve the randomness of the tree when deletions are combined with further insertions, as Knott first observed in 1975 [5].
 
If the order of insertion cannot be relied upon, the tree must be balanced explicitly, that is, arranged so that the two subtrees of each node have approximately the same size. This is easy when all the items are known in advance: the middle key is placed at the root, and the same criterion is applied to each half. No node then has depth greater than $\log_2(n+1)$ [1, Sec. 1]. In a dictionary, however, items are inserted and deleted at unpredictable times, and rebuilding the whole tree after every change would be too expensive. The central difficulty is therefore to keep the tree balanced *while* it changes, at a low cost for each update.

### 1.4 Earlier approaches
 
The first solutions to this difficulty adjusted the shape of the tree after each insertion or deletion. The basic tool for doing so is the *rotation*, an operation that moves a child above its parent by changing a constant number of pointers [4, Sec. 13.2]. In the following figure, $x$ and $y$ are nodes, while $A$, $B$ and $C$ are subtrees:
 
```text
        y                             x
       / \      right rotation       / \
      x   C    --------------->     A   y
     / \       <---------------        / \
    A   B       left rotation         B   C
```
 
In both configurations the keys appear in the same left-to-right order: $A$, $x$, $B$, $y$, $C$. A rotation therefore changes the depth of the nodes without violating the search rule, and a suitable sequence of rotations can shorten a branch that has become too long.
 
The remaining question is when to rotate, and in which direction. The earliest answer was given by Adel'son-Vel'skii and Landis in 1962, with the structure now known as the AVL tree [6]. It requires that, at every node, the heights of the two subtrees differ by at most one. Each node stores information about this difference, and whenever an update violates the condition, rotations are applied to restore it. Several later structures follow the same scheme with a different balance condition:
 
| Structure | Authors and year | Balance condition |
|---|---|---|
| AVL trees | Adel'son-Vel'skii and Landis, 1962 [6] | The heights of the two subtrees of a node differ by at most one |
| (*a*, *b*)-trees | Bayer and McCreight, 1972 [7] | Each internal node, except possibly the root, has between *a* and *b* children, and all leaves have the same depth |
| BB(α)-trees | Nievergelt and Reingold, 1973 [8] | The sizes of the two subtrees of a node remain within a fixed proportion, determined by α |
| Red-black trees | Guibas and Sedgewick, 1978 [9] | Nodes are coloured red or black, and rules on the colours limit the length of every path [4, Ch. 13] |
 
All these structures guarantee that searches, insertions and deletions take $O(\log n)$ time even in the worst case. This guarantee has a price: the nodes must store balance information, and the procedures that restore the condition are relatively complex [1, Sec. 1].
 
In 1985, Sleator and Tarjan showed that both disadvantages could be avoided. Their *splay trees* store no balance information and use a very simple rule: whenever an item is accessed, it is moved to the root by a sequence of rotations [10]. The resulting guarantee is of a different kind. The $O(\log n)$ bound is *amortized*, which means that it holds for the average cost over a sufficiently long sequence of operations, while a single operation may be slower.
 
The simplicity of splay trees, however, introduces a new cost, because the tree is restructured even when an item is only searched for. According to Aragon and Seidel, this is a serious drawback in two situations [1, Sec. 1]:
 
1. **When rotations are expensive.** Some structures used in computational geometry, such as *range trees*, attach to each node a second structure that describes the items in its subtree. Since a rotation changes the content of the subtrees involved, these secondary structures must be completely recomputed. A method that performs many rotations is then unusable.
2. **When writing to memory is expensive.** In a system with a cache or with paging, data are transferred between a fast memory and a slower one. A block of data that has been modified must eventually be written back to the slower memory, whereas an unmodified one need not be. A search that modifies the tree therefore causes additional transfers.
 
At the end of the 1980s, the available methods thus offered either complex algorithms or frequent restructuring. A preferable solution would be as simple as the splay tree, but would perform few rotations and leave the tree unchanged during searches. This is the combination that Aragon and Seidel sought.
 
### 1.5 The origin of treaps
 
Cecilia R. Aragon and Raimund G. Seidel presented their solution in 1989 at the IEEE Symposium on Foundations of Computer Science (FOCS) [1]. The conference paper is an extended abstract; a longer version, with complete proofs and pseudocode, was published in *Algorithmica* in 1996 [2].
 
Their idea can be understood from the observation made in Section 1.3. A binary search tree built by inserting the keys in random order has, on average, a small depth. The obstacle is that the order of arrival is determined by the user and may be unfavourable. Aragon and Seidel overcame this obstacle by separating the shape of the tree from the order of arrival. When an item is inserted, the algorithm assigns it a random number, called its *priority*. The tree is then always kept in the shape that it would have if the items had been inserted in order of decreasing priority.
 
Since the priorities are random, this imaginary insertion order is random as well, and the tree has a small depth on average. This remains true even if the items actually arrive in sorted order.
 
The use of randomness as a substitute for balancing rules was also being explored in a different form. In the same year, William Pugh proposed the *skip list*, a structure based on linked lists in which random choices replace explicit balancing [11]. In the 1996 version, Aragon and Seidel describe the performance of the two structures as virtually identical [2, Sec. 8].
 
### 1.6 How treaps work
 
#### From priorities to heap order
 
To maintain the shape described above, the algorithm needs a condition that can be verified locally, by comparing each node only with its neighbours. This condition follows from the imaginary insertion order. In a binary search tree without rotations, a node is always inserted after its parent. If the items are inserted in order of decreasing priority, every node must therefore have a lower priority than its parent.
 
This property is well known in computer science as *heap order*. A tree in which no node has a higher priority than its parent is called a *max-heap*, and its root contains the highest priority [4, Sec. 6.1].
 
#### Definition
 
A *treap* is a binary tree in which each node has a key and a priority, and which satisfies two conditions at the same time [1, Sec. 2]:
 
- the keys are **in-order**, as in a binary search tree;
- the priorities are in **heap-order**, as in a max-heap.
 
The name reflects this double nature, since it combines the words *tree* and *heap*.
 
If all keys and all priorities are distinct, the two conditions determine the tree completely. The item with the highest priority must be the root. The keys then establish which items belong to the left subtree and which to the right one, and the same argument applies to each subtree. For a given set of items and priorities there is thus exactly one treap, whatever the order in which the items were inserted.
 
When the priorities are chosen at random, independently and from the same continuous distribution, the authors call the treap a *randomized search tree* [1, Sec. 3].
 
#### Operations
 
A treap is searched exactly like an ordinary binary search tree. The priorities are ignored and the tree is not modified, so the drawback of splay trees does not arise.
 
An insertion consists of two phases, one for each condition. First, the new item is attached as a leaf in the position determined by its key, so that the keys are in order. Its priority, however, may be higher than that of its parent. In this case, the item is rotated upwards until its parent has a higher priority or the item becomes the root. Since rotations preserve the order of the keys, both conditions hold at the end.
 
The following example shows the insertion of key 40 with priority 85. Each node is written as `key:priority`.
 
```text
 (a) attached as a leaf      (b) left rotation at 30     (c) left rotation at 20
 
        50:90                       50:90                       50:90
       /     \                     /     \                     /     \
   20:70     70:80             20:70     70:80             40:85     70:80
       \                           \                       /
       30:60                       40:85               20:70
           \                       /                       \
           40:85               30:60                       30:60
```
 
In (a), the new item has a higher priority than its parent (85 > 60), so it is rotated above it. In (b), the same occurs with the new parent (85 > 70). In (c), the parent has a higher priority (90 > 85), and the procedure stops.
 
A deletion performs the same steps in reverse. The item is rotated downwards until it becomes a leaf, and is then removed. At each step, the child with the higher priority is the one that moves up, so that heap order is preserved among the remaining items.
 
#### Cost
 
The time required by each operation depends on the depth of the nodes involved, which is logarithmic on average. Searches, insertions and deletions therefore take expected time $O(\log n)$, where the expectation is taken over the random choice of the priorities [1, Theorem 1].
 
The number of rotations is even more favourable. An insertion or a deletion requires, on average, fewer than two rotations, regardless of the size of the tree. Moreover, the expected update time remains $O(\log n)$ even if the cost of a rotation is proportional to the size of the rotated subtree [1, Theorem 1].
 
### 1.7 Rediscovery and terminology
 
Although the method was new, the structure on which it is based was not. Aragon and Seidel acknowledge this in a footnote: Herbert Edelsbrunner had pointed out to them that the same data structure had been introduced in 1980 by Jean Vuillemin, under the name *Cartesian tree* [1, footnote 1; 12].
 
A Cartesian tree stores items that have two values. It is a binary search tree with respect to the first value and a heap with respect to the second [14]. An ordinary binary search tree can also be regarded as a Cartesian tree in which the second value is the time of insertion, because every node is inserted after its parent [14]. In their work, Aragon and Seidel replaced the time of insertion, which the algorithm cannot control, with a random number, which it can. 
 
The name "treap" has a separate history. According to the same footnote, it was first used by Edward McCreight for a different structure, but he later abandoned it in favour of *priority search tree* [1, footnote 1]. McCreight's structure, published in 1985, also combines search order on one value with heap order on another. Its purpose is different, however. Both values belong to the data, and are used to answer geometric queries, whereas in the treap of Aragon and Seidel the priority has no meaning for the user and serves only to balance the tree [13].
 
The treap can therefore be described as a partial rediscovery: the structure was already known, while its use as a randomized balancing method was new.
 
### 1.8 Mathematical limits
 
The results presented so far concern average behaviour. Unlike the balanced trees of Section 1.4, a treap offers no guarantee for the worst case: if the random priorities are particularly unfavourable, the tree may still become a chain, and an operation may take time proportional to $n$. To evaluate this limit, it is necessary to establish what the typical depth of a node is, and how likely it is to be greatly exceeded.
 
#### Typical depth
 
The expected depth of any node in a treap with $n$ nodes is less than $1 + 2\ln n$ [2, Theorem 4.7]. Expressed in base 2, this corresponds to about $1.39\log_2 n$ for large $n$ [16], while no node of a perfectly balanced tree has depth greater than $\log_2(n+1)$ [1, Sec. 1]. On average, a treap is therefore somewhat deeper than an ideal tree, but its depth grows at the same logarithmic rate.
 
#### Probability of an unfavourable tree
 
An average alone does not exclude that very deep trees occur frequently. Seidel and Aragon show that this is not the case, because the depth of a node is tightly concentrated around its expected value [2, Sec. 4.1].
 
They first give an extreme example. The probability that the node with the smallest key has depth $n$, which means that all the other nodes lie on the path between it and the root, is only $1/n!$ [2, Sec. 4.1]. Since the factorial grows very rapidly, this event becomes extremely unlikely even for moderate values of $n$.
 
They then prove a more general result, which concerns any node and any large depth. If $D(x)$ is the depth of a node $x$, then for $n > 1$ and any $c > 1$ [2, Lemma 4.8]
 
$$\Pr[D(x) \ge 1 + 2c\ln n] < 2\left(\frac{n}{e}\right)^{-c\ln(c/e)}.$$
 
The parameter $c$ indicates how far the depth exceeds its typical value: the larger $c$ is, the deeper the node considered, and the smaller the bound on the probability. From this lemma the authors conclude that the probability that the height of the whole tree is more than logarithmic is exceedingly small, and that its expected height is therefore also logarithmic. They also recall a result by Devroye, according to which the ratio between the height and $\ln n$ approaches approximately 4.311 as $n$ increases [2, Sec. 4.1].
 
The worst case is thus possible in theory, but very unlikely when $n$ is large. This is the sense in which the treap replaces a certain guarantee with a probabilistic one.
 
### 1.9 Later developments
 
The first development was due to the original authors themselves. Their 1996 article added complete proofs and pseudocode to their paper from 1989, and developed in detail the questions of limited randomness and of priorities that are not stored [2].
 
In the same period, Martínez and Roura proposed an alternative to the priorities. In their *randomized binary search trees*, presented in 1996 and published in full in 1998, each node stores the size of its subtree, and this value determines the probabilities of the random choices. The resulting trees have the same random distribution as treaps.
 
The original work, however, lacked an experimental evaluation. In 1989, Aragon and Seidel had stated that their algorithms "should be fast in practice", but also that they had not yet been able to compare them with other search trees [1, Abstract and Sec. 5]. Blelloch and Reid-Miller carried out such a comparison in 1998, and found that treaps perform about as well as splay trees, red-black trees and skip list [15].
 
More recently, Tarjan, Levy and Timmel reconsidered both the priorities and the rotations. Their *zip trees*, described in 2019, are defined by the authors as essentially treaps with two changes. The priorities are drawn from a geometric distribution, so that they require fewer bits, and the rotations are replaced by operations that separate or merge entire paths of the tree [16].

## 2. Reconstruction
 
### 2.1 Approach
 
The 1989 paper contains no pseudocode. It defines the treap precisely, but describes the operations on it only in words [1, Sec. 2]. The reconstruction therefore consists in translating this description into explicit procedures. Such a translation requires some details that the description leaves open. When this occurs, we refer to the 1996 version, in which the same authors provide recursive pseudocode for the elementary operations [2, Fig. 3]. When neither paper provides an answer, the choice is ours. To keep these cases distinct, each procedure below is followed by a note on its origin, the ambiguities are collected in Section 2.5, and the decisions that belong to our implementation are listed in Section 2.6.
 
### 2.2 Representation
 
A treap $T$ is represented by a pointer to its root, `T.root`, which is `NIL` if the treap is empty. Each node has the following fields:
 
| Field | Content | Origin |
|---|---|---|
| `key` | The value that identifies the item | [1, Sec. 2] |
| `priority` | The random value that determines the shape of the tree | [1, Sec. 2] |
| `left`, `right` | Pointers to the two children, or `NIL` | Binary tree structure in [1, Sec. 2] |
| `parent` | Pointer to the parent, or `NIL` for the root | Required by the project interface |
| `value` | The data associated with the key | Required by the project interface |
 
The `parent` field deserves a comment. The 1996 pseudocode does not use it, because its procedures are recursive and return to the parent when each call ends [2, Fig. 3]. The 1989 text, instead, describes insertion as a movement from a leaf towards the root, in which each node is compared with its parent. With a `parent` field, this description can be translated directly into a loop. We therefore adopt the iterative form, which is closer to the wording of the primary source.
 
At the end of every operation, two conditions must hold for each node $x$ [1, Sec. 2]:
 
- **in-order:** the keys in the left subtree of $x$ are smaller than `x.key`, and those in the right subtree are larger;
- **heap-order:** if $x$ is not the root, `x.priority` is not greater than `x.parent.priority`.
 
### 2.3 Pseudocode
 
#### Rotations
 
Insertion and deletion both rely on rotations, which are therefore presented first. The 1989 paper defines them by means of a figure, reproduced in Section 1.4 [1, Fig. 1]. A right rotation at a node moves its left child above it, and a left rotation moves its right child above it.
 
```text
ROTATE-RIGHT(T, y)                      // y.left must not be NIL
    x ← y.left
    y.left ← x.right                    // subtree B passes from x to y
    if x.right ≠ NIL
        x.right.parent ← y
    REPLACE-CHILD(T, y, x)              // x takes the place of y
    x.right ← y
    y.parent ← x
 
ROTATE-LEFT(T, x)                       // x.right must not be NIL
    y ← x.right
    x.right ← y.left                    // subtree B passes from y to x
    if y.left ≠ NIL
        y.left.parent ← x
    REPLACE-CHILD(T, x, y)              // y takes the place of x
    y.left ← x
    x.parent ← y
 
REPLACE-CHILD(T, u, v)                  // links v to the parent of u
    v.parent ← u.parent
    if u.parent = NIL
        T.root ← v
    else if u = u.parent.left
        u.parent.left ← v
    else
        u.parent.right ← v
```
 
*Origin:* the effect of the rotations is that of Figure 1 in [1]. The update of the parent pointers follows the standard procedure described in [4, Sec. 13.2]. `REPLACE-CHILD` is an auxiliary procedure that we introduced to avoid repeating the same instructions.
 
#### Search
 
The paper states that an item is accessed "via the usual search tree algorithm" [1, Sec. 2]. The priorities are not used.
 
```text
SEARCH(T, k)
    x ← T.root
    while x ≠ NIL and x.key ≠ k
        if k < x.key
            x ← x.left
        else
            x ← x.right
    return x                            // NIL if k is not in T
```
 
*Origin:* [1, Sec. 2]; the algorithm is the standard one for binary search trees [4, Sec. 12.2].
 
#### Insertion
 
The paper divides insertion into two phases. In the first, the new item is attached as a leaf according to its key. In the second, heap order is restored by rotating the item upwards "as long as it has a parent with smaller priority", or until it becomes the root [1, Sec. 2]. The two phases correspond to the two loops of the following procedure.
 
```text
INSERT(T, k, v)
    // Phase 1: find the leaf position determined by the key
    p ← NIL
    x ← T.root
    while x ≠ NIL
        p ← x
        if k < x.key
            x ← x.left
        else if k > x.key
            x ← x.right
        else
            return                      // k is already in T 
 
    z ← NEW-NODE(k, v)
    z.priority ← RANDOM()
    z.parent ← p
    if p = NIL
        T.root ← z
    else if k < p.key
        p.left ← z
    else
        p.right ← z
 
    // Phase 2: restore heap order
    while z.parent ≠ NIL and z.parent.priority < z.priority
        if z = z.parent.left
            ROTATE-RIGHT(T, z.parent)
        else
            ROTATE-LEFT(T, z.parent)
```
 
*Origin:* both phases and the condition of the second loop come from [1, Sec. 2]. The behaviour when the key is already present comes from [2, Fig. 3].
 
#### Deletion
 
The paper obtains deletion by "inverting" insertion. The item is first located, then rotated downwards until it becomes a leaf, and finally removed. The direction of each rotation depends on the priorities of the two children [1, Sec. 2]: the child with the higher priority must move up, since it will become the parent of the other.
 
```text
DELETE(T, k)
    x ← SEARCH(T, k)
    if x ≠ NIL
        ROTATE-DOWN-AND-REMOVE(T, x)
 
ROTATE-DOWN-AND-REMOVE(T, x)
    while x.left ≠ NIL or x.right ≠ NIL
        if x.right = NIL or (x.left ≠ NIL and x.left.priority > x.right.priority)
            ROTATE-RIGHT(T, x)          // the left child moves up
        else
            ROTATE-LEFT(T, x)           // the right child moves up
 
    // x is now a leaf
    if x.parent = NIL
        T.root ← NIL
    else if x = x.parent.left
        x.parent.left ← NIL
    else
        x.parent.right ← NIL
    free x
```
 
*Origin:* [1, Sec. 2]. The explicit tests for a missing child are ours. The 1996 version avoids them by means of a special node with priority $-\infty$, which takes the place of every missing child [2, Fig. 3].
 
#### Split and join
 
The paper also shows that insertion and deletion are sufficient to obtain two further operations [1, Sec. 2]. *Split* divides a treap into two treaps, which contain the keys smaller and larger than a given value $a$. *Join* performs the opposite operation on two treaps, provided that all the keys of the first are smaller than those of the second.
 
To split a treap, an item with key $a$ and infinite priority is inserted. Because of heap order, this item reaches the root. Because of in-order, its left subtree then contains exactly the keys smaller than $a$, and its right subtree those larger than $a$. To join two treaps, they are attached as the subtrees of a temporary root, which is then deleted.
 
```text
SPLIT(T, a)                             // a must not be a key of T (Section 2.5)
    INSERT(T, a) with priority +∞ instead of RANDOM()
    r ← T.root
    T1.root ← r.left
    T2.root ← r.right
    set the parent of T1.root and T2.root, if not NIL, to NIL
    free r
    return T1, T2
 
JOIN(T1, T2)                            // every key of T1 < every key of T2
    r ← temporary node
    r.left ← T1.root
    r.right ← T2.root
    set the parent of T1.root and T2.root, if not NIL, to r
    T.root ← r
    ROTATE-DOWN-AND-REMOVE(T, r)
    return T
```
 
*Origin:* [1, Sec. 2]. The management of the parent pointers and the release of the temporary nodes are ours. These operations are included to complete the reconstruction, although the project interface does not require them.
 
### 2.4 Ambiguities in the source
 
The translation revealed some points on which the 1989 text is not explicit or can be interpreted in more than one way. They are listed here with the interpretation adopted.
 
1. **Equal keys.** The definition of in-order admits keys equal to that of a node in its left subtree, but immediately afterwards the paper assumes that all keys are distinct [1, Sec. 2]. It does not specify what happens if a key that is already present is inserted again. The 1996 version uses strict inequalities in the definition, and its insertion procedure leaves the treap unchanged in this case [2, Sec. 2 and Fig. 3]. We adopt this interpretation in the pseudocode.
 
2. **Equal priorities.** The theory assumes continuous random variables, for which equal priorities have probability zero. The paper adds that, in practice, random integers from a sufficiently large range, such as 0 to $2^{31}$, are adequate [1, Sec. 3]. With integers, however, equal values are possible, and the paper does not specify how to treat them. We apply its wording literally: an item is rotated upwards only if its parent has a *smaller* priority, so that no rotation takes place when the two are equal. For deletion, when the two children have the same priority, we follow the 1996 pseudocode and move up the right child [2, Fig. 3]. Heap order is preserved in both cases, but the treap is no longer uniquely determined.
 
3. **Splitting at an existing key.** The paper does not specify the result of a split when $a$ is already a key of the treap. The combination of the procedures in the 1996 version does not resolve the question, because insertion leaves the treap unchanged if the key is present, so that no node with infinite priority reaches the root [2, Fig. 3]. We therefore require that $a$ is not a key of the treap.
 
4. **Two possible implementations.** The main text of the paper describes insertion and deletion by means of rotations, and obtains split and join from them. A footnote adds that, in practice, it is preferable to proceed in the opposite direction, by implementing split and join as iterative procedures and by deriving insertion and deletion from them. It also states that the two forms are operationally equivalent [1, footnote 2]. Since the footnote gives no further details, we reconstruct the version described in the main text.

## 3. Legacy

## 4. Experimental evaluation

## References
 
1. C. R. Aragon and R. G. Seidel, "Randomized Search Trees", *Proc. 30th Annual Symposium on Foundations of Computer Science (FOCS)*, IEEE, 1989, pp. 540–545. [doi:10.1109/SFCS.1989.63531](https://doi.org/10.1109/SFCS.1989.63531)
2. R. Seidel and C. R. Aragon, "Randomized Search Trees", *Algorithmica*, vol. 16, 1996, pp. 464–497. [doi:10.1007/BF01940876](https://doi.org/10.1007/BF01940876) 
3. T. N. Hibbard, "Some Combinatorial Properties of Certain Trees With Applications to Searching and Sorting", *Journal of the ACM*, vol. 9, no. 1, 1962, pp. 13–28. [doi:10.1145/321105.321108](https://doi.org/10.1145/321105.321108)
4. T. H. Cormen, C. E. Leiserson, R. L. Rivest and C. Stein, *Introduction to Algorithms*, 4th ed., MIT Press, 2022. Used for terminology only.
5. C. Martínez and S. Roura, "Randomized Binary Search Trees", *Journal of the ACM*, vol. 45, no. 2, 1998, pp. 288–323. [doi:10.1145/274787.274812](https://doi.org/10.1145/274787.274812). An early version appeared at the European Symposium on Algorithms in 1996. 
6. G. M. Adel'son-Vel'skii and E. M. Landis, "An algorithm for the organization of information", *Soviet Mathematics Doklady*, vol. 3, 1962, pp. 1259–1262. Cited in [1].
7. R. Bayer and E. McCreight, "Organization and maintenance of large ordered indices", *Acta Informatica*, vol. 1, 1972, pp. 173–189. Cited in [1].
8. J. Nievergelt and E. M. Reingold, "Binary search trees of bounded balance", *SIAM Journal on Computing*, vol. 2, 1973, pp. 33–43. Cited in [1].
9. L. J. Guibas and R. Sedgewick, "A dichromatic framework for balanced trees", *Proc. 19th FOCS*, 1978, pp. 8–21. Cited in [1].
10. D. D. Sleator and R. E. Tarjan, "Self-adjusting binary search trees", *Journal of the ACM*, vol. 32, 1985, pp. 652–686. Cited in [1].
11. W. Pugh, "Skip Lists: A Probabilistic Alternative to Balanced Trees", Technical Report CS-TR-2190, University of Maryland, 1989. Cited in [1]. Journal version: *Communications of the ACM*, vol. 33, 1990, pp. 668–676.
12. J. Vuillemin, "A Unifying Look at Data Structures", *Communications of the ACM*, vol. 23, no. 4, 1980, pp. 229–239. [doi:10.1145/358841.358852](https://doi.org/10.1145/358841.358852). Cited in [1]. 
13. E. M. McCreight, "Priority Search Trees", *SIAM Journal on Computing*, vol. 14, no. 2, 1985, pp. 257–276. [doi:10.1137/0214021](https://doi.org/10.1137/0214021)
14. L. Devroye, "On Random Cartesian Trees", *Random Structures and Algorithms*, vol. 5, no. 2, 1994, pp. 305–327. [Author's copy](https://luc.devroye.org/Devroye-RandomCartesianTrees-1994.pdf)
15. G. E. Blelloch and M. Reid-Miller, "Fast Set Operations Using Treaps", *Proc. 10th Annual ACM Symposium on Parallel Algorithms and Architectures (SPAA)*, 1998, pp. 16–26. [doi:10.1145/277651.277660](https://doi.org/10.1145/277651.277660)
16. R. E. Tarjan, C. C. Levy and S. Timmel, "Zip Trees", arXiv:1806.06726, version of November 2019. [arXiv](https://arxiv.org/abs/1806.06726)
 
