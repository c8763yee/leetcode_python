# LeetCode C 語言資料結構模板

每個 `.c` 檔都是獨立模板。選擇 LeetCode 的 C 語言，將需要的模板貼在題目函式前面，再保留題目指定的函式名稱與參數。設計題可以讓題目指定的 `Create`、`Free` 等函式包裝模板的操作。

| 模板 | 操作與時間複雜度 | 練習題 |
| --- | --- | --- |
| [動態陣列](vector.c) | `IntVector_push` 攤銷 O(1)、`IntVector_pop` O(1)、`IntVector_reserve` 最壞 O(n) | 78 Subsets |
| [堆疊 Stack](stack.c) | `IntStack_push`、`IntStack_top`、`IntStack_pop` 都是 O(1) | 20 Valid Parentheses、739 Daily Temperatures |
| [佇列 Queue／雙端佇列 Deque](deque.c) | 環形陣列，兩端插入、查看、移除都是 O(1) | 622 Design Circular Queue、641 Design Circular Deque、239 Sliding Window Maximum |
| [單向鏈結串列](linked_list.c) | `List_reverse` 反轉、`List_middle` 找中點、`List_merge_sorted` 合併，時間與走訪節點數成正比，額外空間 O(1) | [206 反轉](../../easy/206.ReverseLinkedList/c/solution.c)、[876 中點](../../easy/876.MiddleOfTheLinkedList/c/solution.c)、[21 合併](../../easy/21.MergeTwoSortedLists/c/solution.c) |
| [雙向鏈結串列](doubly_linked_list.c) | 循環哨兵節點，插入、移除與移到首位都是 O(1) | [146 LRU Cache](../../medium/146.LRUCache/c/solution.c) |
| [二元樹與 BST](binary_tree.c) | 前序、中序、後序 O(n)，BST 搜尋 O(h)，其中 h 為樹高 | 94 Binary Tree Inorder Traversal、[700 BST 搜尋](../../easy/700.SearchinaBinarySearchTree/c/solution.c) |
| [二元堆 Heap／優先佇列](heap.c) | 支援最小堆與最大堆，建堆 O(n)、查看堆頂 O(1)、插入和取出 O(log n) | 215 Kth Largest Element in an Array、[3066 最小堆](../../medium/3066.MinimumOperationstoExceedThresholdValueII/c/solution.c) |
| [整數雜湊表 Hash Map／Set](hash_map.c) | 線性探測，支援插入、更新、查找、刪除。表內保有足夠空位且雜湊分布均勻時平均 O(1)，最壞 O(容量) | [1 Two Sum](../../easy/1.TwoSum/c/solution.c)、705 Design HashSet、706 Design HashMap |
| [圖的鄰接串列與 BFS](graph.c) | 支援有向邊與無向邊，加邊 O(1)，走訪 O(V + E) | 1971 Find if Path Exists in Graph、743 Network Delay Time（只使用鄰接串列） |
| [並查集 Union-Find／DSU](dsu.c) | 路徑折半與按集合大小合併，查找與合併攤銷 O(α(n)) | 547 Number of Provinces、684 Redundant Connection |
| [字典樹 Trie](trie.c) | 支援小寫英文字母，插入、完整單字與前綴查找皆為 O(L)，其中 L 為字串長度 | 208 Implement Trie |
| [樹狀陣列 Fenwick Tree](fenwick_tree.c) | 單點加值、前綴和、區間和均為 O(log n) | 307 Range Sum Query - Mutable、315 Count of Smaller Numbers After Self |
| [線段樹 Segment Tree](segment_tree.c) | 建樹 O(n)，單點賦值、區間和均為 O(log n) | 307 Range Sum Query - Mutable |
| [數值運算巨集](math_macros.c) | `abs`、`min`、`max` 是 O(1)，`sum` 加總 n 個元素是 O(n) | 1672 Richest Customer Wealth、[3516 找出最近的人](../../easy/3516.FindClosestPerson/c/solution.c) |

## 貼到題目裡

以第 206 題為例，貼上 [linked_list.c](linked_list.c)，再接上 LeetCode 指定的函式。

```c
struct ListNode *reverseList(struct ListNode *head) {
    return List_reverse(head);
}
```

`linked_list.c` 和 `binary_tree.c` 預設使用題目提供的 `struct ListNode` 和 `struct TreeNode`。本機單獨編譯這兩個檔案時，可加上 `-DLC_LOCAL_NODES` 啟用內建節點定義。

同一份 [deque.c](deque.c) 也可當作 FIFO 佇列。BFS 從尾端加入、從前端取出。做單調佇列時可改存陣列索引，從前端移除過期索引，從尾端維護單調性。

```c
void queue_example(void) {
    struct IntDeque *queue = IntDeque_init(3);
    if (!queue)
        return;

    IntDeque_push_back(queue, 10);
    IntDeque_push_back(queue, 20);

    int value;
    if (IntDeque_pop_front(queue, &value)) {
        /* value == 10 */
    }
    IntDeque_free(queue);
}
```

## 數值運算巨集

將 [math_macros.c](math_macros.c) 貼在題目函式前，即可在函式內使用 `abs(x)`、`min(a, b)`、`max(a, b)` 和 `sum(array, count)`。巨集透過 `__auto_type` 與 `__typeof__` 推導暫存變數的型態，並以 GNU Statement Expression `({ ... })` 傳回運算結果。每個參數只求值一次。

`abs`、`min` 和 `max` 適用於標準 C 整數型態。三者都用比較結果建立遮罩，以位元操作選值，不使用分支。傳入 `abs` 的值須能以結果型態表示其絕對值，例如 `abs(INT_MIN)` 的數學結果會超出 `int` 的範圍。

`sum(array, count)` 可接收陣列或指向第一個元素的指標。`count` 須介於 0 和可讀取的元素數之間，為 0 時回傳 0。

```c
const long long values[] = {1, 2, 3};
long long total = sum(values, sizeof(values) / sizeof(values[0]));
```

結果型態遵循 C 的整數提升與算術轉換。`sum` 的累加型態以元素型態推導，例如 `short` 元素會以 `int` 累加，`long long` 元素會以 `long long` 累加。請確認運算結果在該型態的範圍內，包括 `sum` 的每一步累加結果。

## 位元操作巨集

`BIT(bit)` 回傳單一位元的遮罩。`GENMASK(high, low)` 回傳從 `low` 到 `high` 的連續位元遮罩，包含兩端。兩者都回傳 `unsigned long`，索引從 0 開始，須小於 `unsigned long` 的位元數，且 `low <= high`。

`set_bit(value, bit)`、`clear_bit(value, bit)` 和 `toggle_bit(value, bit)` 會原地更新可修改的無號整數，並回傳更新後的值。`bit` 須介於 0 與該整數型態的最高有效位元索引之間。

```c
unsigned flags = GENMASK(5, 3);  /* 0x38 */
set_bit(flags, 0);              /* 0x39 */
clear_bit(flags, 3);            /* 0x31 */
toggle_bit(flags, 4);           /* 0x21 */
```

## 指定元素型態

除了數值運算巨集，每份模板都提供 `X_DEFINE` 巨集，並在檔尾產生一組內建版本。多數巨集的參數依序是型態與 `Name`，Heap 和 Hash Map 的額外參數見下表。貼上需要的模板後，在題目函式外呼叫對應的巨集。`Name` 同時用於 `struct Name` 和 `Name_*` 函式；單向串列與二元樹操作題目提供的節點，只產生 `Name_*` 函式。同一份模板可以用不同的 `Name` 產生多組操作，例如 `struct IntStack` 搭配 `IntStack_push`，以及 `struct PointStack` 搭配 `PointStack_push`。

| 模板 | 巨集與自訂範例 | 內建型態與前綴 |
| --- | --- | --- |
| [Stack](stack.c) | `STACK_DEFINE(struct Point, PointStack)` | `struct IntStack`、`IntStack_*` |
| [Vector](vector.c) | `VECTOR_DEFINE(struct Point, PointVector)` | `struct IntVector`、`IntVector_*` |
| [Deque](deque.c) | `DEQUE_DEFINE(struct Point, PointDeque)` | `struct IntDeque`、`IntDeque_*` |
| [Heap](heap.c) | `HEAP_DEFINE(int, IndexHeap, cmp_by_dist)`，第三個參數是與 `qsort` 相同格式的比較函式 | `struct IntHeap`（元素為 `long long`）、`IntHeap_*` |
| [Hash Map](hash_map.c) | `HASH_MAP_DEFINE(long long, int, LongMap)`，參數依序為 key、value、`Name` | `struct IntHashMap`、`IntHashMap_*` |
| [Graph](graph.c) | `GRAPH_DEFINE(long long, LongGraph)`，`Type` 是邊權重 | `struct Graph`、`Graph_*` |
| [DSU](dsu.c) | `DSU_DEFINE(int, IntDsu)`，`Type` 是節點索引與集合大小 | `struct Dsu`（`size_t`）、`Dsu_*` |
| [Trie](trie.c) | `TRIE_DEFINE(int, IntTrie)`，`Type` 是子節點索引 | `struct Trie`（`size_t`）、`Trie_*` |
| [Fenwick Tree](fenwick_tree.c) | `FENWICK_TREE_DEFINE(int, IntFenwick)`，`Type` 是值與總和 | `struct FenwickTree`（`long long`）、`FenwickTree_*` |
| [Segment Tree](segment_tree.c) | `SEGMENT_TREE_DEFINE(int, IntSegmentTree)`，`Type` 是值與總和 | `struct SegmentTree`（`long long`）、`SegmentTree_*` |
| [雙向鏈結串列](doubly_linked_list.c) | `DLIST_DEFINE(struct Pair, LruNode)`，`Name` 是節點型態 | `struct DListNode`（`int value`）、`DListNode_*` |
| [單向鏈結串列](linked_list.c) | `LIST_DEFINE(struct MyNode, MyList)`，第一個參數是含 `val`、`next` 的節點 | `List_*`，操作 `struct ListNode` |
| [二元樹與 BST](binary_tree.c) | `BINARY_TREE_DEFINE(struct MyNode, MyTree)`，第一個參數是含 `val`、`left`、`right` 的節點 | `Tree_*`，操作 `struct TreeNode` |

以下以 Stack 為例。Vector 可用 `struct PointVector *v = PointVector_init();` 建立，並用 `PointVector_destroy(v)` 釋放。Deque 可用 `struct PointDeque *d = PointDeque_init(2);` 建立，用完呼叫 `PointDeque_free(d)`。

```c
struct Point {
    int row;
    int col;
};

STACK_DEFINE(struct Point, PointStack)

void example(void) {
    struct PointStack *stack = PointStack_init(2);
    if (!stack)
        return;

    PointStack_push(stack, (struct Point){.row = 1, .col = 2});
    struct Point point;
    if (PointStack_pop(stack, &point)) {
        /* point.row == 1，point.col == 2 */
    }
    PointStack_free(stack);
}
```

Heap 的第三個參數是比較函式，格式與 `qsort` 相同：`int cmp(const void *a, const void *b)`。`*a` 小於、等於或大於 `*b` 時，分別回傳負數、0 或正數。`Name_init(capacity, true)` 建立最小堆，先取出最小的元素；傳入 `false` 則建立最大堆。內建的 `IntHeap` 使用 `IntHeap_cmp` 比較 `long long`。比較函式須在 `HEAP_DEFINE` 之前宣告。下例依全域陣列 `dist` 排序頂點索引：

```c
int dist[100];

static int cmp_by_dist(const void *a, const void *b) {
    int x = dist[*(const int *)a];
    int y = dist[*(const int *)b];
    return (x > y) - (x < y);
}

HEAP_DEFINE(int, IndexHeap, cmp_by_dist)
```

Hash Map 的 key 須為整數型態，傳入浮點數或指標會在編譯時期失敗。DSU 和 Trie 的 `Type` 須為整數型態，`init` 會拒絕超出 `Type` 範圍的數量，例如 `uint8_t` 最多 255 個節點。`Type` 直接接在 `*` 前面，陣列或函式指標型態請先用 `typedef` 命名。

如果只需要自訂型態，可在貼上的模板前加上 `#define STACK_NO_DEFAULT` 停用內建版本，再於模板後寫 `STACK_DEFINE(char, CharStack)`。其他模板依巨集名稱使用 `X_NO_DEFAULT`，例如 `VECTOR_NO_DEFAULT`、`HASH_MAP_NO_DEFAULT`、`SEGMENT_TREE_NO_DEFAULT`、`DLIST_NO_DEFAULT`。

## 容量、索引與記憶體

各容器的 `Name_init` 會配置容器及其內部儲存空間，並回傳指標。配置失敗會回傳 `NULL`，操作前應先檢查。用完請呼叫對應的釋放函式。下表使用內建名稱。

| 模板 | 建立 | 釋放 |
| --- | --- | --- |
| Heap | `IntHeap_init(capacity, min_heap)` | `IntHeap_free(heap)` |
| Hash Map | `IntHashMap_init(capacity)` | `IntHashMap_free(map)` |
| Graph | `Graph_init(vertex_count, edge_capacity)` | `Graph_free(graph)` |
| DSU | `Dsu_init(n)` | `Dsu_free(dsu)` |
| Trie | `Trie_init(capacity)` | `Trie_free(trie)` |
| Fenwick Tree | `FenwickTree_init(n)` | `FenwickTree_free(tree)` |
| Segment Tree | `SegmentTree_init(n)` | `SegmentTree_free(tree)` |

- 動態陣列以 `struct IntVector *vector = IntVector_init();` 建立。它會自行擴容，用完呼叫 `IntVector_destroy(vector)` 釋放容器與緩衝區。若題目要求回傳緩衝區，可先將 `vector->size` 存入 `*returnSize`，保存 `vector->data`，並將 `vector->data` 設為 `NULL`，再呼叫 `IntVector_destroy(vector)` 並回傳保存的指標。
- `IntStack_init(capacity)` 和 `IntDeque_init(capacity)` 都會配置容器與固定容量的緩衝區，用完分別呼叫 `IntStack_free(stack)` 和 `IntDeque_free(deque)` 釋放兩者。
- Heap 可用 `IntHeap_push` 逐筆加入資料，或先填入 `heap->data` 的前 `count` 個元素，再用 `IntHeap_build(heap, count)` 原地建堆。對於 `pop`、`top`、`get` 等回傳 `bool` 的操作，傳入有效的輸出指標，並在成功後讀取結果。
- 單向串列的反轉與合併會改接原節點，合併的兩串列應各自有序且互不相交。偶數長度的 `List_middle` 回傳後半段的第一個節點。雙向串列以 `struct DListNode *sentinel = DListNode_init();` 建立哨兵，`sentinel->next == sentinel` 表示空串列。插入前，節點應已脫離任何串列。用完先移除各節點，再呼叫 `free(sentinel)`。樹的遞迴走訪會使用 O(h) 呼叫堆疊。
- 雜湊表容量可先取預計不同 key 數的兩倍以上。刪除會留下供插入重用的標記，大量刪除後查找可能變慢。當作 Set 時，所有 value 存 `1` 即可。
- 圖與並查集的頂點從 `0` 開始編號。每條有向邊使用一個 edge 欄位，每條無向邊使用兩個。`Graph_bfs(graph, start)` 回傳長度為 `vertex_count` 的距離陣列，用完以 `free` 釋放。`distance[v] == -1` 代表不可達，其他值是最少邊數。起點無效或配置失敗時回傳 `NULL`。`Dsu_union` 回傳 `false` 代表兩個節點原本就在同一集合。
- Trie 至少要有一個節點的容量給根。容量可按「1 加上所有待插入單字的長度總和」估算。插入時若字元超出 `a` 到 `z` 或容量不足，會回傳 `false`。
- `SegmentTree_init(n)` 建立的所有值都是 0。要以 O(n) 載入初始陣列時，先將第 i 個值寫入 `tree->data[tree->size + i]`，再呼叫 `SegmentTree_build(tree)` 計算內部節點。只寫入葉節點而沒有呼叫 `build` 時，區間和會出錯。這種寫法也讓 `int` 陣列能直接載入 `long long` 的線段樹。線段樹與樹狀陣列皆使用零起始索引與半開區間 `[left, right)`，例如查索引 2 到 4 的總和時傳入 `(2, 5)`。線段樹可直接賦值，樹狀陣列要用新舊值的差量更新。請依題目上限確認差值及運算中的總和都在 `long long` 範圍內。
