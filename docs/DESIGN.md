# Amiport · Design guide

![Amiport mark](../assets/amiport/mark.svg)

**Amiport** is the project brand. **Ami OS** is its Linux distribution. Use the
wordmark in the website header and the product name for the download page,
boot menu and desktop. The lowercase lettering in the artwork is intentional;
in prose, write “Amiport” and “Ami OS”.

## Choose the right asset

| Asset | Purpose | Placement |
| --- | --- | --- |
| [Wordmark](../assets/amiport/wordmark.svg) | Website navigation and title slides | Dark surfaces, at least 144 × 32 CSS pixels |
| [Mark](../assets/amiport/mark.svg) | App icon, favicon or compact header | Dark surfaces, at least 16 × 16 CSS pixels |
| [Passage](../assets/amiport/wallpaper.svg) | 3840 × 2160 artwork for KDE Plasma | Crop to fill; keep the left side quiet for icons |
| [CSS tokens](../assets/amiport/tokens.css) | Web colors, type, spacing, focus and motion | Import once; use the variables rather than copying values |

The open arch and its small central landing form an **A**. Keep the two shapes
together. Leave at least one quarter of the mark's height clear on every side.
Do not stretch the lettering or outline it to force it onto a light surface.
On a light page, place the wordmark inside a dark panel. Link the header logo
to the home page and label it “Amiport home”. When the same name is already
visible beside an icon, use an empty alt attribute for that decorative icon.

## Dark surfaces, red actions

| Token (`--ami-` prefix) | Hex | Role |
| --- | --- | --- |
| `canvas` | `#0B0B0E` | Main background |
| `panel` | `#18181D` | Raised sections |
| `ink` | `#FAFAFA` | Headings and body text |
| `muted` | `#BBBCC5` | Captions, file sizes and build dates |
| `accent` | `#FF5260` | Underlined links, focus rings and the mark |
| `action` | `#C6132D` | Primary button fill |
| `action-hover` | `#AA1025` | Hovered primary button fill |
| `on-action` | `#FFFFFF` | Text on either button fill |
| `control-border` | `#767982` | Interactive boundaries |
| `divider` | `#303037` | Decorative dividers only |

Measured contrast ratios for opaque, solid colors:

| Foreground | On canvas | On panel |
| --- | ---: | ---: |
| Main text | 18.83:1 | 16.95:1 |
| Secondary text | 10.40:1 | 9.36:1 |
| Accent links | 6.20:1 | 5.58:1 |
| Control border | 4.52:1 | 4.07:1 |

White button text measures **5.95:1** on the normal fill and **7.47:1** on
hover. The brighter accent is for text on dark backgrounds, not for button
fills with white text. The dark red hover fill alone is not a sufficient
boundary on a dark panel. Use a visible border when a boundary is necessary.
Never use a shade of red alone to distinguish a failed build from a completed
one. Add a plain text status and an icon with a distinct shape.

## Interaction and typography

- Use the platform UI font at 16 px or larger for normal text, with 1.5 line
  spacing. Reserve monospace for commands, version strings and checksums.
- Use the 4 px spacing scale. Give touch controls at least 44 × 44 CSS pixels
  of usable space. Wrap long filenames and hashes rather than hiding them.
- Use a 3 px accent outline with a 4 px dark offset for keyboard focus.
  Keep that outline visible when content scrolls. Leave system high-contrast
  colors enabled and honor reduced-motion preferences.
- On the desktop, keep controls native to KDE Plasma. A wallpaper and a
  website palette are not a complete Plasma theme; describe only what ships.

## Release copy

Use **Ami OS Basic**, **Ami OS Server** and **Ami OS Business**. Show the
edition, build stage and architecture together, for example
`Ami OS Basic · alpha · x86_64`. Lead with what someone can do, then note limits.
For example: “Try the desktop in a virtual machine. This alpha does not
install to disk.”

Only show a download button when its target exists. A build in progress
should link to the build log, not to an imaginary ISO. List checksums and
test results beside the corresponding image. Do not equate stricter defaults
with independent security testing, or advertise features that have not been
verified.
