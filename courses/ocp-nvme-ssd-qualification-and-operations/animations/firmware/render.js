const name = document.body.dataset.scene;
const timing = window.firmwareTiming[name];
const svg = document.querySelector("svg");
const titles = {
  activation: [
    ["Capture the starting state", "Record the active revision and available firmware slots."],
    ["Stage the candidate image", "Firmware Image Download transfers image data to the controller."],
    ["Choose the activation action", "Firmware Commit selects a slot and an activation action supported by the controller."],
    ["Verify the running image", "Read the reported state and confirm the controller can serve work."]
  ],
  trust: [
    ["Establish the hardware anchor", "The device starts its trust chain from a protected root of trust."],
    ["Authenticate firmware before boot", "Firmware verification links the signed image to a trusted signing identity."],
    ["Request device evidence", "An external verifier uses SPDM to request identity and measurement evidence."],
    ["Compare against the reference", "The verifier checks authenticated measurements against an approved firmware reference."]
  ]
};
const defs = '<defs><marker id="tip" viewBox="0 0 12 12" refX="11" refY="6" markerWidth="4" markerHeight="4" orient="auto"><path fill="#343895" d="M0 0L12 6L0 12Z"/></marker></defs>';
svg.insertAdjacentHTML("afterbegin", defs + '<rect width="1920" height="1080" fill="#fafbf8"/><rect x="80" y="91" width="13" height="72" class="accent"/><text id="title" x="124" y="152" class="head"/><text id="intro" x="124" y="224" class="intro"/>');
const clamp = x => Math.max(0, Math.min(1, x));
window.renderAt = seconds => {
  const starts = timing.cues.map(c => c[1]);
  let stage = starts.reduce((a,start,i) => seconds >= start ? i : a, 0);
  document.querySelector("#title").textContent = titles[name][stage][0];
  document.querySelector("#intro").textContent = titles[name][stage][1];
  for (const el of svg.querySelectorAll("[data-start], [data-end]")) {
    const s = Number(el.dataset.start || 0);
    const delay = Number(el.dataset.delay || 0);
    const inFactor = s || delay ? clamp((seconds - starts[s] - delay)/0.65) : 1;
    const end = el.dataset.end;
    el.style.opacity = String(end !== undefined && seconds >= starts[Number(end)] ? 0 : inFactor);
  }
  const fill = document.querySelector("#download");
  if(fill) fill.setAttribute("width", String(486 * clamp((seconds - starts[1]) / Math.min(5,(starts[2]-starts[1])*.6))));
};
document.body.dataset.durationMs = timing.duration * 1000;
document.body.dataset.posterMs = (timing.duration - 1) * 1000;
window.setTeachingTime = ms => window.renderAt(ms / 1000);
window.renderAt(0);
