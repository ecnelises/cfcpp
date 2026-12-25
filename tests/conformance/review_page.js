(() => {
  "use strict";
  const form = document.getElementById("filters");
  const matrix = document.getElementById("matrix");
  const empty = document.getElementById("none");
  const counter = document.getElementById("counter");
  const claims = Array.from(matrix.querySelectorAll(".claim"), node => ({
    node,
    text: node.textContent.toLowerCase(),
    editions: Array.from(node.querySelectorAll(".state[data-review]"), el => el.dataset)
  }));

  function update() {
    const {query, edition, review, focus} = form.elements;
    const words = query.value.trim().toLowerCase().split(/\s+/);
    matrix.dataset.edition = edition.value;
    let count = 0;
    for (const claim of claims) {
      const match = claim.editions.some(item =>
        (!edition.value || item.year === edition.value) &&
        (!review.value || item.review === review.value) &&
        (!focus.value || item.flags.split(" ").includes(focus.value))
      ) && words.every(word => claim.text.includes(word));
      claim.node.hidden = !match;
      if (match) count++;
    }
    counter.textContent = count + " / " + claims.length;
    empty.hidden = count !== 0;
  }

  function followLink() {
    const target = document.getElementById(location.hash.slice(1));
    if (!target || !target.classList.contains("claim")) return;
    if (target.hidden) form.reset();
    target.open = true;
    requestAnimationFrame(() => target.scrollIntoView());
  }

  form.hidden = false;
  form.addEventListener("input", update);
  form.addEventListener("submit", event => event.preventDefault());
  form.addEventListener("reset", () => queueMicrotask(update));
  window.addEventListener("hashchange", followLink);
  update();
  followLink();
})();
