window.GBC_GAMES = [
  {
    slug: "turbo-run",
    rom: "turbo_run.gbc",
    title: "TURBO RUN",
    genre: "Arcade Highway Racer",
    shell: "Ruby Red Shell",
    accent: "#ef4444",
    boxImage: "assets/box_turbo_run.jpg",
    cartPrice: 29,
    boxPrice: 45,
    tagline: "Weave your red sports car through 3 lanes of coastal highway traffic at 60 FPS.",
    desc: "High-speed Game Boy Color arcade racing built in C with GBDK-2020. Features hardware scrolling asphalt, turbo boost, braking, colorful traffic cars, and PSG chiptune sound effects.",
    controls: [
      ["Arrows / D-Pad", "Steer Left & Right"],
      ["Z / A Button", "Turbo Boost"],
      ["X / B Button", "Brake"],
      ["Enter / Start", "Start & Restart"]
    ]
  },
  {
    slug: "star-blaster",
    rom: "star_blaster.gbc",
    title: "STAR BLASTER",
    genre: "Vertical Space Shooter",
    shell: "Ice Cyan Shell",
    accent: "#06b6d4",
    boxImage: "assets/box_star_blaster.jpg",
    cartPrice: 29,
    boxPrice: 45,
    tagline: "Pilot a cyan starfighter through a scrolling starfield and blast neon alien waves.",
    desc: "Classic vertical shmup action tailored for Game Boy Color. Dodge swooping saucers, fire rapid plasma bolts, and survive escalating waves with 3 hull points.",
    controls: [
      ["Arrows / D-Pad", "8-Way Ship Movement"],
      ["Z or X (A / B)", "Fire Plasma Laser"],
      ["Enter / Start", "Start & Restart"]
    ]
  },
  {
    slug: "brick-smash",
    rom: "brick_smash.gbc",
    title: "BRICK SMASH",
    genre: "Neon Brick Breaker",
    shell: "Berry Pink Shell",
    accent: "#ec4899",
    boxImage: "assets/box_brick_smash.jpg",
    cartPrice: 29,
    boxPrice: 45,
    tagline: "Smash through 4 vibrant neon rows of bricks with crisp angled paddle physics.",
    desc: "A snappy synthwave-colored brick breaker for Game Boy Color. Hit the paddle edges for sharper rebounds, clear full boards for 100-point bonuses, and chase high scores.",
    controls: [
      ["Arrows / D-Pad", "Move Paddle Left & Right"],
      ["Enter / Z", "Start & Restart"],
      ["Pro Tip", "Paddle edges create steeper angles"]
    ]
  },
  {
    slug: "snake-byte",
    rom: "snake_byte.gbc",
    title: "SNAKE BYTE",
    genre: "Classic Color Snake",
    shell: "Emerald Green Shell",
    accent: "#22c55e",
    boxImage: "assets/box_snake_byte.jpg",
    cartPrice: 29,
    boxPrice: 45,
    tagline: "Slither across a checkered emerald garden, eat bright apples, and outrun your tail.",
    desc: "Pure handheld arcade Snake reimagined in vibrant Game Boy Color palettes. Every apple grows your snake and cranks up the pace.",
    controls: [
      ["Arrows / D-Pad", "Steer Up / Down / Left / Right"],
      ["Enter / Z", "Start & Restart"],
      ["Objective", "Eat apples without hitting walls or tail"]
    ]
  },
  {
    slug: "sky-hopper",
    rom: "sky_hopper.gbc",
    title: "SKY HOPPER",
    genre: "Endless Flappy Arcade",
    shell: "Dandelion Yellow Shell",
    accent: "#eab308",
    boxImage: "assets/box_sky_hopper.jpg",
    cartPrice: 29,
    boxPrice: 45,
    tagline: "Flap through randomized green pipes under a bright GBC sky with tight gravity.",
    desc: "One-button arcade reflex challenge for Game Boy Color. Smooth fixed-point gravity, scrolling clouds, instant restarts, and chiptune score chimes.",
    controls: [
      ["Z / Up Arrow", "Flap Wings"],
      ["Enter / Start", "Start & Restart"],
      ["Objective", "Clear as many pipes as possible"]
    ]
  },
  {
    slug: "meteor-dodge",
    rom: "meteor_dodge.gbc",
    title: "METEOR DODGE",
    genre: "Cyber Arena Survival",
    shell: "Amber Orange Shell",
    accent: "#f97316",
    boxImage: "assets/box_meteor_dodge.jpg",
    cartPrice: 29,
    boxPrice: 45,
    tagline: "Dash across a neon cyber grid grabbing gold coins while dodging bouncing fire meteors.",
    desc: "Fast-paced 8-way arena survival on Game Boy Color. Hold A to trigger your cyber dash, snatch coins, and survive as more bouncing meteors enter the grid.",
    controls: [
      ["Arrows / D-Pad", "8-Way Movement"],
      ["Z / A Button", "Hold for Dash Boost"],
      ["Enter / Start", "Start & Restart"]
    ]
  }
];

window.renderGamePage = function (slug) {
  const game = window.GBC_GAMES.find(g => g.slug === slug);
  if (!game) return;

  document.documentElement.style.setProperty("--game-accent", game.accent);
  document.title = game.title + " — GBC Mini Arcade";

  const root = document.getElementById("game-page-root");
  let selectedEdition = "box";

  const moreGames = window.GBC_GAMES.filter(g => g.slug !== slug);

  root.innerHTML = `
    <a class="breadcrumb" href="../index.html">&larr; Back to Game Catalog</a>

    <div class="game-header">
      <div class="eyebrow">${game.genre} &middot; ${game.shell}</div>
      <h1>${game.title}</h1>
      <p>${game.desc}</p>
    </div>

    <!-- Playable Emulator Section (Game Page Only) -->
    <section class="play-section">
      <div class="bezel">
        <div class="bezel-top">
          <span class="power-led"><span class="led-dot"></span> POWER</span>
          <span>GAME BOY COLOR</span>
        </div>
        <div class="screen-wrap">
          <iframe src="../play.html?rom=${encodeURIComponent(game.rom)}" allow="autoplay; fullscreen; gamepad" title="${game.title} GBC Emulator"></iframe>
        </div>
      </div>

      <div class="play-sidebar">
        <h2>PLAY IN BROWSER</h2>
        <p style="color: var(--muted); font-size: 14px;">
          Running the authentic 32 KB <code>${game.rom}</code> ROM right in your browser. Works with keyboard, touch, and Bluetooth controllers.
        </p>

        <div class="controls-box">
          <h3>Controls</h3>
          <div class="controls-grid">
            ${game.controls.map(([k, v]) => `<kbd>${k}</kbd><span>${v}</span>`).join("")}
          </div>
        </div>

        <div class="btn-stack">
          <a class="btn btn-primary" href="../roms/${game.rom}" download="${game.rom}">
            &#8681; Download Free .GBC ROM (32 KB)
          </a>
          <a class="btn btn-secondary" href="../play.html?rom=${encodeURIComponent(game.rom)}" target="_blank" rel="noopener">
            &#x26F6; Open Fullscreen Tab
          </a>
        </div>
      </div>
    </section>

    <!-- Physical Box Set & Cartridge Section -->
    <section class="physical-section" id="buy">
      <div class="product-photo">
        <img src="../${game.boxImage}" alt="${game.title} Physical Game Boy Color Box Set and Translucent Cartridge" />
        <div class="product-caption">
          <span>Collector's Box Set + ${game.shell} Cartridge</span>
          <span>Region-Free GBC</span>
        </div>
      </div>

      <div class="buy-panel">
        <div class="buy-eyebrow">Limited Physical Edition</div>
        <h2>OWN THE PHYSICAL CARTRIDGE</h2>
        <p class="buy-desc">
          Play <strong>${game.title}</strong> on original Game Boy Color hardware, Analogue Pocket, or ModRetro Chromatic with a custom translucent ${game.shell.toLowerCase()} cartridge.
        </p>

        <div class="edition-list">
          <button type="button" class="edition-opt selected" data-ed="box">
            <div>
              <div class="edition-name">Collector's Box Set</div>
              <div class="edition-sub">Translucent cart + embossed retail box + 16p color manual + protector</div>
            </div>
            <div class="edition-price">$${game.boxPrice}</div>
          </button>

          <button type="button" class="edition-opt" data-ed="cart">
            <div>
              <div class="edition-name">Cartridge Only</div>
              <div class="edition-sub">Translucent ${game.shell.toLowerCase()} GBC cart + clear dust case</div>
            </div>
            <div class="edition-price">$${game.cartPrice}</div>
          </button>
        </div>

        <ul class="spec-list">
          <li>Real 32 KB flash PCB — works on Game Boy Color, GBA/SP &amp; Analogue Pocket</li>
          <li>Glossy UV-printed cartridge label &amp; archival retail box</li>
          <li>Instant free <code>${game.rom}</code> digital download included</li>
        </ul>

        <button type="button" class="btn btn-primary" id="open-buy-btn" style="width:100%; padding:14px 18px; font-size:15px;">
          Buy Physical Cartridge — $${game.boxPrice}
        </button>
      </div>
    </section>

    <!-- More Games -->
    <div class="more-head">MORE CARTRIDGES IN THE COLLECTION</div>
    <div class="more-grid">
      ${moreGames.map(m => `
        <a class="more-card" href="${m.slug}.html">
          <img src="../${m.boxImage}" alt="${m.title} Box Set" loading="lazy" />
          <span>${m.title}</span>
        </a>
      `).join("")}
    </div>

    <!-- Checkout / Pre-Order Modal -->
    <div class="modal-backdrop" id="buy-modal" aria-hidden="true">
      <div class="modal" role="dialog" aria-modal="true" aria-labelledby="modal-title">
        <div class="modal-head">
          <h3 id="modal-title">RESERVE CARTRIDGE</h3>
          <button type="button" class="close-btn" id="close-modal" aria-label="Close">&times;</button>
        </div>
        <div id="modal-body"></div>
      </div>
    </div>
  `;

  const editionButtons = root.querySelectorAll(".edition-opt");
  const openBuyBtn = document.getElementById("open-buy-btn");
  const modal = document.getElementById("buy-modal");
  const modalBody = document.getElementById("modal-body");
  const closeModalBtn = document.getElementById("close-modal");

  function currentPrice() {
    return selectedEdition === "box" ? game.boxPrice : game.cartPrice;
  }

  function currentEditionName() {
    return selectedEdition === "box" ? "Collector's Box Set" : "Cartridge Only";
  }

  editionButtons.forEach(btn => {
    btn.addEventListener("click", () => {
      selectedEdition = btn.dataset.ed;
      editionButtons.forEach(b => b.classList.toggle("selected", b === btn));
      openBuyBtn.textContent = `Buy Physical Cartridge — $${currentPrice()}`;
    });
  });

  function renderOrderForm() {
    const unit = currentPrice();
    modalBody.innerHTML = `
      <div class="order-summary">
        <div>
          <strong>${game.title}</strong><br/>
          <span style="color:var(--muted)">${currentEditionName()} (${game.shell})</span>
        </div>
        <strong id="order-total" style="color:#fde047; font-size:18px;">$${unit}</strong>
      </div>
      <form id="order-form">
        <div class="form-field">
          <label for="buyer-name">Full Name</label>
          <input id="buyer-name" type="text" required placeholder="Alex Retro" />
        </div>
        <div class="form-field">
          <label for="buyer-email">Email (for order confirmation &amp; tracking)</label>
          <input id="buyer-email" type="email" required placeholder="alex@example.com" />
        </div>
        <div class="form-row">
          <div class="form-field">
            <label for="buyer-qty">Quantity</label>
            <select id="buyer-qty">
              <option value="1">1</option>
              <option value="2">2</option>
              <option value="3">3</option>
              <option value="5">5</option>
            </select>
          </div>
          <div class="form-field">
            <label for="buyer-region">Shipping Region</label>
            <select id="buyer-region">
              <option value="US / Canada">US / Canada</option>
              <option value="Asia-Pacific">Asia-Pacific</option>
              <option value="Europe / UK">Europe / UK</option>
              <option value="Rest of World">Rest of World</option>
            </select>
          </div>
        </div>
        <p class="modal-note">
          Pre-order reservation (no payment charged yet). We'll email you when your batch of ${game.title} cartridges is ready to ship.
        </p>
        <button type="submit" class="btn btn-primary" style="width:100%; padding:13px;">
          Confirm Pre-Order Reservation
        </button>
      </form>
    `;

    const qtySel = document.getElementById("buyer-qty");
    const totalEl = document.getElementById("order-total");
    qtySel.addEventListener("change", () => {
      totalEl.textContent = "$" + (unit * Number(qtySel.value));
    });

    document.getElementById("order-form").addEventListener("submit", (e) => {
      e.preventDefault();
      const name = document.getElementById("buyer-name").value.trim();
      const email = document.getElementById("buyer-email").value.trim();
      const qty = Number(qtySel.value);
      const total = unit * qty;
      const orderId = "GBC-" + Math.random().toString(36).slice(2, 7).toUpperCase();

      modalBody.innerHTML = `
        <div class="order-success">
          <div class="check">&#10003;</div>
          <h4>RESERVATION SAVED!</h4>
          <p>
            Thanks, <strong>${name}</strong>! Your reservation <code>${orderId}</code> for
            <strong>${qty}&times; ${game.title} (${currentEditionName()})</strong> ($${total})
            has been logged for <strong>${email}</strong>.
          </p>
          <button type="button" class="btn btn-primary" id="done-modal" style="width:100%;">
            Back to ${game.title}
          </button>
        </div>
      `;
      document.getElementById("done-modal").addEventListener("click", closeModal);
    });
  }

  function openModal() {
    renderOrderForm();
    modal.classList.add("open");
    modal.setAttribute("aria-hidden", "false");
  }

  function closeModal() {
    modal.classList.remove("open");
    modal.setAttribute("aria-hidden", "true");
  }

  openBuyBtn.addEventListener("click", openModal);
  closeModalBtn.addEventListener("click", closeModal);
  modal.addEventListener("click", (e) => { if (e.target === modal) closeModal(); });
};
