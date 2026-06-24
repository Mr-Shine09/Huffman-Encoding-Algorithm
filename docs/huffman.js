// ==========================================================
// File: huffman.js
// Purpose:
//   Faithful browser port of the CIS 22C Honors C++ Huffman
//   pipeline: HashTable (frequency counting) -> SortedLinkedList
//   (priority ordering by ascending frequency) -> Binary Tree
//   (greedy pair-merging) -> recursive code generation.
//
//   Tie-breaking is kept identical to the C++ version:
//     * Leaves are produced in ascending character-code order
//       (HashTable::getFrequencyList scans slots 0..255).
//     * SortedLinkedList::insertSorted places a new node AFTER any
//       existing nodes of equal frequency (the `<=` walk), so among
//       equal frequencies, insertion order is preserved.
// ==========================================================

// --- TreeNode: mirrors Benn's TreeNode class -------------------------
class TreeNode {
  constructor(character, frequency, left = null, right = null) {
    this.character = character; // null for internal nodes
    this.frequency = frequency;
    this.left = left;
    this.right = right;
  }
  isLeaf() {
    return this.left === null && this.right === null;
  }
}

// --- countFrequencies: mirrors HashTable -----------------------------
// Direct-address hashing on char code. Returns leaves in ascending
// char-code order, exactly like getFrequencyList().
function countFrequencies(text) {
  const table = new Map(); // charCode -> {character, frequency}
  for (const ch of text) {
    const code = ch.codePointAt(0);
    if (!table.has(code)) table.set(code, { character: ch, frequency: 1 });
    else table.get(code).frequency++;
  }
  // Scan slots in ascending code order (the 0..255 sweep).
  return [...table.entries()]
    .sort((a, b) => a[0] - b[0])
    .map(([, v]) => v);
}

// --- SortedLinkedList::insertSorted -----------------------------------
// Insert `node` keeping the array sorted ascending by frequency, with
// new equal-frequency nodes landing AFTER existing equal ones.
function insertSorted(list, node) {
  let i = 0;
  while (i < list.length && list[i].frequency <= node.frequency) i++;
  list.splice(i, 0, node);
}

// --- buildHuffmanTree: SortedLinkedList + greedy merges ---------------
// Returns { root, steps } where steps records each merge for animation.
function buildHuffmanTree(freqList) {
  const steps = [];
  if (freqList.length === 0) return { root: null, steps };

  let list = [];
  for (const f of freqList) insertSorted(list, new TreeNode(f.character, f.frequency));

  // Edge case: a single unique character.
  if (list.length === 1) {
    return { root: list[0], steps };
  }

  while (list.length > 1) {
    const left = list.shift();   // removeFront()
    const right = list.shift();  // removeFront()
    const merged = new TreeNode(null, left.frequency + right.frequency, left, right);
    steps.push({
      leftFreq: left.frequency,
      rightFreq: right.frequency,
      leftLabel: nodeLabel(left),
      rightLabel: nodeLabel(right),
      combined: merged.frequency,
    });
    insertSorted(list, merged);
  }
  return { root: list[0], steps };
}

function nodeLabel(node) {
  if (node.isLeaf()) return displayChar(node.character);
  return "•";
}

// --- generateCodes: recursive traversal, left=0 right=1 ---------------
function generateCodes(node, code, codes) {
  if (node === null) return;
  if (node.isLeaf()) {
    codes.set(node.character, code === "" ? "0" : code);
    return;
  }
  generateCodes(node.left, code + "0", codes);
  generateCodes(node.right, code + "1", codes);
}

// --- encode / decode --------------------------------------------------
function encode(text, codes) {
  let bits = "";
  for (const ch of text) bits += codes.get(ch) ?? "";
  return bits;
}

function decode(bits, root) {
  if (!root || bits.length === 0) return "";
  if (root.isLeaf()) return root.character.repeat(bits.length);
  let out = "";
  let cur = root;
  for (const bit of bits) {
    cur = bit === "0" ? cur.left : cur.right;
    if (!cur) return null; // invalid encoding
    if (cur.isLeaf()) {
      out += cur.character;
      cur = root;
    }
  }
  return out;
}

function toAsciiBinary(ch) {
  const code = ch.codePointAt(0);
  return code.toString(2).padStart(8, "0");
}

// --- display helpers --------------------------------------------------
function displayChar(ch) {
  if (ch === " ") return "␣";
  if (ch === "\n") return "⏎";
  if (ch === "\t") return "⇥";
  return ch;
}

// Full pipeline in one call.
function runHuffman(text) {
  const freqList = countFrequencies(text);
  const { root, steps } = buildHuffmanTree(freqList);
  const codes = new Map();
  generateCodes(root, "", codes);
  const encoded = encode(text, codes);
  return { text, freqList, root, steps, codes, encoded };
}

if (typeof module !== "undefined") {
  module.exports = { runHuffman, countFrequencies, buildHuffmanTree, generateCodes, encode, decode, toAsciiBinary };
}
