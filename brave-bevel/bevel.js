// Brave themes can't border the page area, so draw a click-through overlay
// over the viewport instead. Fullscreen elements sit in the top layer, above
// any z-index, so video fullscreen covers the bevel without extra handling.
(() => {
  const HTML_NS = "http://www.w3.org/1999/xhtml";
  // viewport.css makes the page scrollbar this wide; it then draws the
  // right/bottom edge itself, outside the scrollbar.
  const STYLED_SCROLLBAR = 18;

  // Same tones as the Waterfox content frame: #7f7f7f then #3f3f3f on the
  // left, #ffffff then #d4d0c8 on the bottom/right, listed top layer first.
  // The top only gets the #3f3f3f line because Brave already draws a grey
  // separator under the toolbar, which stands in for the outer #7f7f7f.
  const shadows = (right, bottom) =>
    [
      bottom && "inset 0 -1px 0 #ffffff",
      right && "inset -1px 0 0 #ffffff",
      "inset 1px 0 0 #7f7f7f",
      bottom && "inset 0 -2px 0 #d4d0c8",
      right && "inset -2px 0 0 #d4d0c8",
      "inset 2px 0 0 #3f3f3f",
      "inset 0 1px 0 #3f3f3f",
    ]
      .filter(Boolean)
      .join(", ");

  const host = document.createElementNS(HTML_NS, "redmond2k-bevel");
  // Inline !important so page stylesheets (e.g. "* { all: unset }") can't move it.
  host.setAttribute(
    "style",
    [
      "all: initial",
      "display: block",
      "position: fixed",
      "inset: 0",
      "margin: 0",
      "padding: 0",
      "border: 0",
      "z-index: 2147483647",
      "pointer-events: none",
      "background: transparent",
      "box-shadow: " + shadows(true, true),
    ]
      .map((rule) => rule + " !important")
      .join("; "),
  );
  host.setAttribute("aria-hidden", "true");

  // Pages that set their own scrollbar width keep a native-sized one, which
  // doesn't draw the edge, so the overlay keeps it in that case.
  const isStyled = (size) => Math.abs(size - STYLED_SCROLLBAR) <= 1;
  let currentShadow = "";
  const updateEdges = () => {
    const viewport = document.scrollingElement || document.documentElement;
    if (!viewport) return;
    const right = !isStyled(window.innerWidth - viewport.clientWidth);
    const bottom = !isStyled(window.innerHeight - viewport.clientHeight);
    const shadow = shadows(right, bottom);
    // Only touch the style on a change; rewriting it repaints the overlay.
    if (shadow === currentShadow) return;
    currentShadow = shadow;
    host.style.setProperty("box-shadow", shadow, "important");
  };

  // Scrollbars come and go as the window resizes and as content grows.
  const resizeObserver = new ResizeObserver(updateEdges);
  window.addEventListener("resize", updateEdges);

  // Some pages replace <html> or wipe its children (document.write, SPA
  // frameworks); watch both and put the overlay back.
  const rootObserver = new MutationObserver(() => attach());
  let watchedRoot = null;

  const attach = () => {
    const root = document.documentElement;
    // Skip SVG/XML documents, where an HTML element wouldn't render.
    if (!root || root.namespaceURI !== HTML_NS) return;
    if (root !== watchedRoot) {
      rootObserver.disconnect();
      rootObserver.observe(root, { childList: true });
      resizeObserver.disconnect();
      resizeObserver.observe(root);
      watchedRoot = root;
    }
    if (host.parentNode !== root) root.appendChild(host);
    updateEdges();
  };

  new MutationObserver(attach).observe(document, { childList: true });
  attach();
})();
