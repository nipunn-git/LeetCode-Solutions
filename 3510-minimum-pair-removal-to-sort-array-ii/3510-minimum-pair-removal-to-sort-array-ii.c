#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    long long sum;
    int idx;
} HeapNode;

typedef struct {
    HeapNode* data;
    int size;
    int cap;
} MinHeap;

static inline bool nodeLess(HeapNode a, HeapNode b) {
    if (a.sum != b.sum) return a.sum < b.sum;
    return a.idx < b.idx;
}

static void heapInit(MinHeap* h, int initialCap) {
    h->data = (HeapNode*)malloc(sizeof(HeapNode) * initialCap);
    h->size = 0;
    h->cap = initialCap;
}

static void heapPush(MinHeap* h, long long sum, int idx) {
    if (h->size == h->cap) {
        h->cap *= 2;
        h->data = (HeapNode*)realloc(h->data, sizeof(HeapNode) * h->cap);
    }
    int cur = h->size++;
    HeapNode node = {sum, idx};

    while (cur > 0) {
        int parent = (cur - 1) >> 1;
        if (nodeLess(node, h->data[parent])) {
            h->data[cur] = h->data[parent];
            cur = parent;
        } else {
            break;
        }
    }
    h->data[cur] = node;
}

static HeapNode heapPop(MinHeap* h) {
    HeapNode top = h->data[0];
    HeapNode last = h->data[--h->size];

    if (h->size > 0) {
        int cur = 0;
        while (true) {
            int left = (cur << 1) + 1;
            if (left >= h->size) break;

            int smallest = left;
            int right = left + 1;
            if (right < h->size && nodeLess(h->data[right], h->data[left])) {
                smallest = right;
            }

            if (nodeLess(h->data[smallest], last)) {
                h->data[cur] = h->data[smallest];
                cur = smallest;
            } else {
                break;
            }
        }
        h->data[cur] = last;
    }
    return top;
}

static void heapFree(MinHeap* h) {
    free(h->data);
}

int minimumPairRemoval(int* nums, int numsSize) {
    if (numsSize <= 1) return 0;

    long long* val = (long long*)malloc(sizeof(long long) * numsSize);
    int* prev = (int*)malloc(sizeof(int) * numsSize);
    int* next = (int*)malloc(sizeof(int) * numsSize);
    bool* removed = (bool*)calloc(numsSize, sizeof(bool));

    for (int i = 0; i < numsSize; ++i) {
        val[i] = (long long)nums[i];
        prev[i] = i - 1;
        next[i] = (i + 1 < numsSize) ? (i + 1) : -1;
    }

    MinHeap pq;
    heapInit(&pq, 3 * numsSize);

    int badPairs = 0;
    for (int i = 0; i + 1 < numsSize; ++i) {
        if (val[i] > val[i + 1]) {
            ++badPairs;
        }
        heapPush(&pq, val[i] + val[i + 1], i);
    }

    int ops = 0;

    while (badPairs > 0 && pq.size > 0) {
        HeapNode top = heapPop(&pq);
        long long sum = top.sum;
        int i = top.idx;

        if (removed[i] || next[i] == -1) continue;
        int j = next[i];
        if (removed[j] || val[i] + val[j] != sum) continue;

        int L = prev[i];
        int R = next[j];

        if (L != -1 && val[L] > val[i]) --badPairs;
        if (val[i] > val[j]) --badPairs;
        if (R != -1 && val[j] > val[R]) --badPairs;

        val[i] = sum;
        removed[j] = true;
        next[i] = R;
        if (R != -1) {
            prev[R] = i;
        }
        ++ops;

        if (L != -1 && val[L] > val[i]) ++badPairs;
        if (R != -1 && val[i] > val[R]) ++badPairs;

        if (L != -1) {
            heapPush(&pq, val[L] + val[i], L);
        }
        if (R != -1) {
            heapPush(&pq, val[i] + val[R], i);
        }
    }

    heapFree(&pq);
    free(val);
    free(prev);
    free(next);
    free(removed);

    return ops;
}