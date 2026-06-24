// ==========================================================
// File: app.js
// Purpose:
//   Wires the Huffman engine (huffman.js) to the interactive page:
//   frequency table, animated tree, code table, encode/decode tools,
//   and live compression stats.
// ==========================================================

const $ = (sel) => document.querySelector(sel);

let state = null; // latest runHuffman result

function rebuild() {
  const text = $("#input-text").value;
  if (text.length === 0) {
    clearAll();
    return;
  }
  state = runHuffman(text);
  renderFrequencies(state);
  renderTree(state);
  renderCodes(state);
  renderEncoded(state);
  renderMerges(state);
}

function clearAll() {
  state = null;
  $("#freq-body").innerHTML = "";
  $("#codes-body").innerHTML = "";
  $("#tree-canvas").innerHTML = "";
  $("#encoded-out").textContent = "";
  $("#stats").innerHTML = "";
  $("#merge-steps").innerHTML = "";
}

// --- Phase 1: frequency table ----------------------------------------
function renderFrequencies({ freqList }) {
  const sorted = [...freqList].sort((a, b) => a.frequency - b.frequency || a.character.codePointAt(0) - b.character.codePointAt(0));
  $("#freq-body").innerHTML = sorted
    .map(
      (f) => `<tr><td class="ch">${escapeHtml(displayChar(f.character))}</td><td>${f.frequency}</td></tr>`
    )
    .join("");
  $("#freq-count").textContent = `${freqList.length} unique`;
}

// --- Phase 4: code table ---------------------------------------------
function renderCodes({ codes, freqList }) {
  const rows = freqList
    .map((f) => ({ ch: f.character, freq: f.frequency, code: codes.get(f.character) }))
    .sort((a, b) => a.code.length - b.code.length || a.ch.codePointAt(0) - b.ch.codePointAt(0));
  $("#codes-body").innerHTML = rows
    .map(
      (r) =>
        `<tr><td class="ch">${escapeHtml(displayChar(r.ch))}</td><td>${r.freq}</td><td class="code">${r.code}</td><td class="ascii">${toAsciiBinary(r.ch)}</td></tr>`
    )
    .join("");
}

// --- Phase 3: tree visualization -------------------------------------
// Computes an (x, depth) layout via in-order positioning, then draws
// edges (labelled 0/1) and nodes into an SVG. Leaves animate in.
function renderTree({ root }) {
  const canvas = $("#tree-canvas");
  canvas.innerHTML = "";
  if (!root) return;

  // Assign x by in-order index, y by depth.
  let order = 0;
  let maxDepth = 0;
  const nodes = [];
  (function layout(node, depth) {
    if (!node) return;
    layout(node.left, depth + 1);
    node._x = order++;
    node._depth = depth;
    maxDepth = Math.max(maxDepth, depth);
    nodes.push(node);
    layout(node.right, depth + 1);
  })(root, 0);

  const cols = order;
  const gapX = 64;
  const gapY = 78;
  const padX = 40;
  const padY = 40;
  const width = Math.max(cols * gapX + padX * 2, 320);
  const height = (maxDepth + 1) * gapY + padY * 2;

  const px = (n) => padX + n._x * gapX;
  const py = (n) => padY + n._depth * gapY;

  const svg = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  svg.setAttribute("viewBox", `0 0 ${width} ${height}`);
  svg.setAttribute("width", width);
  svg.setAttribute("height", height);
  svg.classList.add("tree-svg");

  // Edges first (under nodes).
  const edgeGroup = document.createElementNS("http://www.w3.org/2000/svg", "g");
  let delay = 0;
  (function drawEdges(node) {
    if (!node) return;
    for (const [child, bit] of [[node.left, "0"], [node.right, "1"]]) {
      if (!child) continue;
      const line = document.createElementNS("http://www.w3.org/2000/svg", "line");
      line.setAttribute("x1", px(node));
      line.setAttribute("y1", py(node));
      line.setAttribute("x2", px(child));
      line.setAttribute("y2", py(child));
      line.setAttribute("class", "tree-edge");
      line.style.animationDelay = `${delay * 30}ms`;
      edgeGroup.appendChild(line);

      const label = document.createElementNS("http://www.w3.org/2000/svg", "text");
      label.setAttribute("x", (px(node) + px(child)) / 2 + (bit === "0" ? -8 : 8));
      label.setAttribute("y", (py(node) + py(child)) / 2);
      label.setAttribute("class", `bit-label bit-${bit}`);
      label.textContent = bit;
      edgeGroup.appendChild(label);
      delay++;
      drawEdges(child);
    }
  })(root);
  svg.appendChild(edgeGroup);

  // Nodes.
  let n = 0;
  for (const node of nodes) {
    const g = document.createElementNS("http://www.w3.org/2000/svg", "g");
    g.setAttribute("class", `tree-node ${node.isLeaf() ? "leaf" : "internal"}`);
    g.style.animationDelay = `${n * 40}ms`;
    const circle = document.createElementNS("http://www.w3.org/2000/svg", "circle");
    circle.setAttribute("cx", px(node));
    circle.setAttribute("cy", py(node));
    circle.setAttribute("r", node.isLeaf() ? 17 : 13);
    g.appendChild(circle);

    const t = document.createElementNS("http://www.w3.org/2000/svg", "text");
    t.setAttribute("x", px(node));
    t.setAttribute("y", py(node) + 1);
    t.setAttribute("class", "node-label");
    t.textContent = node.isLeaf() ? displayChar(node.character) : "•";
    g.appendChild(t);

    const f = document.createElementNS("http://www.w3.org/2000/svg", "text");
    f.setAttribute("x", px(node));
    f.setAttribute("y", py(node) + (node.isLeaf() ? 30 : 25));
    f.setAttribute("class", "node-freq");
    f.textContent = node.frequency;
    g.appendChild(f);

    svg.appendChild(g);
    n++;
  }

  canvas.appendChild(svg);
}

// --- merge step log (Phase 3 narrative) ------------------------------
function renderMerges({ steps }) {
  if (steps.length === 0) {
    $("#merge-steps").innerHTML = `<li class="muted">Single unique character — no merges needed.</li>`;
    return;
  }
  $("#merge-steps").innerHTML = steps
    .map(
      (s, i) =>
        `<li><span class="step-n">${i + 1}</span> merge <b>${escapeHtml(s.leftLabel)}</b>(${s.leftFreq}) + <b>${escapeHtml(s.rightLabel)}</b>(${s.rightFreq}) → <b>•</b>(${s.combined})</li>`
    )
    .join("");
}

// --- encode output + stats -------------------------------------------
function renderEncoded({ text, encoded, codes }) {
  const colored = [...text]
    .map((ch) => {
      const code = codes.get(ch) ?? "";
      return `<span class="bitgroup" title="${escapeHtml(displayChar(ch))} = ${code}">${code}</span>`;
    })
    .join("");
  $("#encoded-out").innerHTML = colored;

  const originalBits = [...text].length * 8;
  const encodedBits = encoded.length;
  const saved = originalBits === 0 ? 0 : (1 - encodedBits / originalBits) * 100;
  $("#stats").innerHTML = `
    <div class="stat"><span class="num">${originalBits}</span><span class="lbl">ASCII bits</span></div>
    <div class="stat"><span class="num">${encodedBits}</span><span class="lbl">Huffman bits</span></div>
    <div class="stat highlight"><span class="num">${saved.toFixed(1)}%</span><span class="lbl">smaller</span></div>`;
}

// --- decode tool ------------------------------------------------------
function runDecode() {
  const bits = $("#decode-input").value.replace(/\s+/g, "");
  const out = $("#decode-out");
  if (!state || !state.root) {
    out.textContent = "Build a tree first by entering text above.";
    out.className = "decode-out error";
    return;
  }
  if (!/^[01]*$/.test(bits)) {
    out.textContent = "Only 0s and 1s allowed.";
    out.className = "decode-out error";
    return;
  }
  const result = decode(bits, state.root);
  if (result === null) {
    out.textContent = "Invalid encoding — bit string doesn't map onto the tree.";
    out.className = "decode-out error";
  } else {
    out.textContent = result === "" ? "(empty)" : result;
    out.className = "decode-out ok";
  }
}

function fillDecodeWithEncoded() {
  if (!state) return;
  $("#decode-input").value = state.encoded;
  runDecode();
}

// --- utilities --------------------------------------------------------
function escapeHtml(s) {
  return String(s).replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));
}

// --- wiring -----------------------------------------------------------
window.addEventListener("DOMContentLoaded", () => {
  $("#input-text").addEventListener("input", rebuild);
  $("#decode-btn").addEventListener("click", runDecode);
  $("#decode-fill").addEventListener("click", fillDecodeWithEncoded);
  document.querySelectorAll("[data-sample]").forEach((btn) => {
    btn.addEventListener("click", () => {
      $("#input-text").value = btn.dataset.sample;
      rebuild();
    });
  });
  rebuild();
});
