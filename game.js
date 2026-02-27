(() => {
  const canvas = document.getElementById("game-canvas");
  const ctx = canvas.getContext("2d");
  const startBtn = document.getElementById("start-btn");
  const menuOverlay = document.getElementById("menu-overlay");
  const pauseOverlay = document.getElementById("pause-overlay");

  const PIXELS_PER_METER = 84;
  const WORLD = {
    widthMeters: 72,
    groundY: 0,
    gravity: -9.81,
  };

  const MOVEMENT = {
    walkSpeed: 3.0,
    sprintSpeed: 6.5,
    crouchSpeed: 1.5,
    adsSpeed: 1.0,
    slideStartSpeed: 7.5,
    slideEndSpeed: 3.0,
    slideDuration: 0.8,
    slideCooldown: 1.5,
    jumpHeight: 0.8,
    thrusterHeight: 1.5,
    acceleration: 26,
    deceleration: 20,
  };

  const JUMP_VELOCITY = Math.sqrt(2 * 9.81 * MOVEMENT.jumpHeight);
  const THRUSTER_VELOCITY = Math.sqrt(2 * 9.81 * MOVEMENT.thrusterHeight);

  const STAMINA = {
    max: 100,
    sprintDrainPerSecond: 18,
    regenPerSecond: 20,
    slideCost: 16,
  };

  const ENERGY = {
    max: 100,
    thrusterCost: 25,
    regenPerSecond: 12,
  };

  const state = {
    mode: "menu",
    elapsedTimeSec: 0,
    player: {
      x: 5,
      y: WORLD.groundY,
      vx: 0,
      vy: 0,
      width: 0.72,
      standingHeight: 1.78,
      crouchHeight: 1.18,
      facing: 1,
      onGround: true,
      movementState: "walk",
      stamina: STAMINA.max,
      energy: ENERGY.max,
      slideRemaining: 0,
      slideCooldownRemaining: 0,
      slideDirection: 1,
      thrusterUsed: false,
      crouched: false,
      ads: false,
    },
    cameraX: 0,
    keys: new Set(),
    jumpQueued: false,
  };

  const obstacles = [
    { id: "crate_a", x: 18, y: 0, width: 1.5, height: 1.3 },
    { id: "crate_b", x: 30.5, y: 0, width: 1.2, height: 1.9 },
    { id: "pillar_a", x: 43, y: 0, width: 0.9, height: 2.3 },
    { id: "debris_stack", x: 56, y: 0, width: 2.1, height: 1.0 },
  ];

  function resizeCanvas() {
    const ratio = window.devicePixelRatio || 1;
    const rect = canvas.getBoundingClientRect();
    canvas.width = Math.max(640, Math.floor(rect.width * ratio));
    canvas.height = Math.max(360, Math.floor(rect.height * ratio));
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.scale(ratio, ratio);
  }

  function toScreenX(worldX) {
    return (worldX - state.cameraX) * PIXELS_PER_METER;
  }

  function toScreenY(worldY) {
    const groundPx = canvas.clientHeight * 0.84;
    return groundPx - worldY * PIXELS_PER_METER;
  }

  function clamp(value, min, max) {
    return Math.max(min, Math.min(max, value));
  }

  function pressed(...codes) {
    return codes.some((code) => state.keys.has(code));
  }

  function sprintPressed() {
    return pressed("ShiftLeft", "ShiftRight", "ArrowUp");
  }

  function queueJump() {
    if (state.mode === "playing") {
      state.jumpQueued = true;
    }
  }

  function beginSlide() {
    const p = state.player;
    const moving = Math.abs(p.vx) > 0.25 || pressed("ArrowLeft", "KeyA", "ArrowRight", "KeyD");
    const sprinting = sprintPressed();
    if (!p.onGround || !moving || !sprinting || p.slideCooldownRemaining > 0 || p.stamina < STAMINA.slideCost) {
      return false;
    }

    p.slideRemaining = MOVEMENT.slideDuration;
    p.slideCooldownRemaining = MOVEMENT.slideCooldown;
    p.slideDirection = p.facing || 1;
    p.stamina = clamp(p.stamina - STAMINA.slideCost, 0, STAMINA.max);
    p.crouched = true;
    return true;
  }

  function handleJumpAndThruster() {
    if (!state.jumpQueued) {
      return;
    }
    state.jumpQueued = false;
    const p = state.player;
    if (p.onGround) {
      p.vy = JUMP_VELOCITY;
      p.onGround = false;
      p.thrusterUsed = false;
      p.slideRemaining = 0;
      p.crouched = false;
      return;
    }

    if (!p.thrusterUsed && p.energy >= ENERGY.thrusterCost) {
      p.vy = Math.max(p.vy, THRUSTER_VELOCITY);
      p.energy = clamp(p.energy - ENERGY.thrusterCost, 0, ENERGY.max);
      p.thrusterUsed = true;
    }
  }

  function resolveCollisions() {
    const p = state.player;
    const playerLeft = p.x - p.width * 0.5;
    const playerRight = p.x + p.width * 0.5;
    const playerBottom = p.y;
    const playerTop = p.y + (p.crouched ? p.crouchHeight : p.standingHeight);

    for (const obstacle of obstacles) {
      const obsLeft = obstacle.x;
      const obsRight = obstacle.x + obstacle.width;
      const obsBottom = obstacle.y;
      const obsTop = obstacle.y + obstacle.height;
      const intersects =
        playerRight > obsLeft &&
        playerLeft < obsRight &&
        playerTop > obsBottom &&
        playerBottom < obsTop;

      if (!intersects) {
        continue;
      }

      const fromLeft = playerRight - obsLeft;
      const fromRight = obsRight - playerLeft;
      if (fromLeft < fromRight) {
        p.x -= fromLeft / 2;
      } else {
        p.x += fromRight / 2;
      }
      p.vx = 0;
    }
  }

  function updateMovementState() {
    const p = state.player;
    if (p.slideRemaining > 0) {
      p.movementState = "slide";
      return;
    }
    if (!p.onGround) {
      p.movementState = "jump";
      return;
    }
    if (p.crouched) {
      p.movementState = "crouch";
      return;
    }
    if (p.ads && Math.abs(p.vx) > 0.15) {
      p.movementState = "ads";
      return;
    }
    if (sprintPressed() && Math.abs(p.vx) > MOVEMENT.walkSpeed + 0.3) {
      p.movementState = "sprint";
      return;
    }
    p.movementState = "walk";
  }

  function update(dt) {
    if (state.mode !== "playing") {
      return;
    }
    state.elapsedTimeSec += dt;
    const p = state.player;
    p.slideCooldownRemaining = Math.max(0, p.slideCooldownRemaining - dt);

    const moveInput = (pressed("ArrowRight", "KeyD") ? 1 : 0) - (pressed("ArrowLeft", "KeyA") ? 1 : 0);
    if (moveInput !== 0) {
      p.facing = moveInput > 0 ? 1 : -1;
    }
    p.ads = pressed("KeyQ", "MouseRight");

    handleJumpAndThruster();

    let targetSpeed = MOVEMENT.walkSpeed;
    const canSprint =
      p.onGround &&
      !p.crouched &&
      !p.ads &&
      sprintPressed() &&
      moveInput !== 0 &&
      p.stamina > 0;

    if (p.slideRemaining > 0) {
      p.slideRemaining = Math.max(0, p.slideRemaining - dt);
      const slideAlpha = 1 - p.slideRemaining / MOVEMENT.slideDuration;
      const slideSpeed =
        MOVEMENT.slideStartSpeed +
        (MOVEMENT.slideEndSpeed - MOVEMENT.slideStartSpeed) * clamp(slideAlpha, 0, 1);
      p.vx = p.slideDirection * slideSpeed;
    } else {
      if (p.crouched) {
        targetSpeed = MOVEMENT.crouchSpeed;
      } else if (p.ads) {
        targetSpeed = MOVEMENT.adsSpeed;
      } else if (canSprint) {
        targetSpeed = MOVEMENT.sprintSpeed;
      }

      const targetVx = moveInput * targetSpeed;
      const accel = Math.abs(targetVx) > Math.abs(p.vx) ? MOVEMENT.acceleration : MOVEMENT.deceleration;
      const delta = targetVx - p.vx;
      const maxChange = accel * dt;
      p.vx += clamp(delta, -maxChange, maxChange);
    }

    if (canSprint && p.slideRemaining <= 0) {
      p.stamina = Math.max(0, p.stamina - STAMINA.sprintDrainPerSecond * dt);
    } else {
      p.stamina = Math.min(STAMINA.max, p.stamina + STAMINA.regenPerSecond * dt);
    }
    p.energy = Math.min(ENERGY.max, p.energy + ENERGY.regenPerSecond * dt);

    p.vy += WORLD.gravity * dt;
    p.x += p.vx * dt;
    p.y += p.vy * dt;

    if (p.y <= WORLD.groundY) {
      p.y = WORLD.groundY;
      p.vy = 0;
      p.onGround = true;
      p.thrusterUsed = false;
    } else {
      p.onGround = false;
    }

    p.x = clamp(p.x, p.width * 0.5, WORLD.widthMeters - p.width * 0.5);
    resolveCollisions();
    updateMovementState();

    const viewWidthMeters = canvas.clientWidth / PIXELS_PER_METER;
    state.cameraX = clamp(p.x - viewWidthMeters * 0.5, 0, WORLD.widthMeters - viewWidthMeters);
  }

  function drawBackground() {
    const w = canvas.clientWidth;
    const h = canvas.clientHeight;
    const ground = h * 0.84;
    const grad = ctx.createLinearGradient(0, 0, 0, h);
    grad.addColorStop(0, "#172333");
    grad.addColorStop(1, "#0f1721");
    ctx.fillStyle = grad;
    ctx.fillRect(0, 0, w, h);

    ctx.fillStyle = "#223242";
    for (let i = 0; i < 20; i++) {
      const x = ((i * 240) - state.cameraX * PIXELS_PER_METER * 0.3) % (w + 260) - 130;
      const top = 80 + (i % 5) * 16;
      ctx.fillRect(x, top, 90, ground - top);
    }

    const floor = ctx.createLinearGradient(0, ground, 0, h);
    floor.addColorStop(0, "#324251");
    floor.addColorStop(1, "#293847");
    ctx.fillStyle = floor;
    ctx.fillRect(0, ground, w, h - ground);
  }

  function drawObstacles() {
    for (const obstacle of obstacles) {
      const x = toScreenX(obstacle.x);
      const y = toScreenY(obstacle.y + obstacle.height);
      const w = obstacle.width * PIXELS_PER_METER;
      const h = obstacle.height * PIXELS_PER_METER;

      ctx.fillStyle = "#6a7f93";
      ctx.fillRect(x, y, w, h);
      ctx.fillStyle = "#4c6072";
      ctx.fillRect(x + 6, y + 6, Math.max(0, w - 12), Math.max(0, h - 12));
    }
  }

  function drawPlayer() {
    const p = state.player;
    const height = (p.crouched ? p.crouchHeight : p.standingHeight) * PIXELS_PER_METER;
    const width = p.width * PIXELS_PER_METER;
    const x = toScreenX(p.x - p.width * 0.5);
    const y = toScreenY(p.y + (p.crouched ? p.crouchHeight : p.standingHeight));

    ctx.fillStyle = "#68d3ff";
    ctx.fillRect(x, y, width, height);

    const eyeY = y + 14;
    const eyeX = p.facing > 0 ? x + width - 14 : x + 6;
    ctx.fillStyle = "#03283a";
    ctx.fillRect(eyeX, eyeY, 8, 8);
  }

  function drawHud() {
    if (state.mode !== "playing") {
      return;
    }
    const p = state.player;
    const bars = [
      { label: "STAMINA", value: p.stamina / STAMINA.max, color: "#4de29a", y: 18 },
      { label: "ENERGY", value: p.energy / ENERGY.max, color: "#54b8ff", y: 42 },
    ];
    for (const bar of bars) {
      ctx.fillStyle = "rgba(9, 17, 26, 0.65)";
      ctx.fillRect(16, bar.y, 190, 16);
      ctx.fillStyle = bar.color;
      ctx.fillRect(16, bar.y, Math.max(0, 190 * bar.value), 16);
      ctx.fillStyle = "#0c151f";
      ctx.font = "12px sans-serif";
      ctx.fillText(bar.label, 20, bar.y + 12);
    }

    ctx.fillStyle = "#d7e1ec";
    ctx.font = "13px sans-serif";
    ctx.fillText(`STATE: ${p.movementState.toUpperCase()}`, 16, 72);
    ctx.fillText(`X ${p.x.toFixed(2)}m | Y ${p.y.toFixed(2)}m`, 16, 90);
  }

  function render() {
    drawBackground();
    drawObstacles();
    drawPlayer();
    drawHud();
  }

  function startSimulation() {
    state.mode = "playing";
    menuOverlay.classList.add("hidden");
    pauseOverlay.classList.add("hidden");
    canvas.focus();
  }

  function togglePause() {
    if (state.mode === "menu") {
      return;
    }
    state.mode = state.mode === "paused" ? "playing" : "paused";
    pauseOverlay.classList.toggle("hidden", state.mode !== "paused");
  }

  function toggleCrouchOrSlide() {
    if (state.mode !== "playing") {
      return;
    }
    if (beginSlide()) {
      return;
    }
    if (state.player.onGround) {
      state.player.crouched = !state.player.crouched;
    }
  }

  function requestFullscreenToggle() {
    if (!document.fullscreenElement) {
      document.documentElement.requestFullscreen?.();
    } else {
      document.exitFullscreen?.();
    }
  }

  function normalizedInputKey(event) {
    if (event.code) {
      return event.code;
    }
    return event.key;
  }

  window.addEventListener("keydown", (event) => {
    const key = normalizedInputKey(event);
    state.keys.add(key);
    if (
      event.repeat &&
      (key === "Enter" ||
        key === "Space" ||
        key === "KeyP" ||
        key === "KeyF" ||
        key === "KeyC" ||
        key === "KeyB" ||
        key === "ArrowDown")
    ) {
      return;
    }

    if (key === "Enter" && state.mode === "menu") {
      startSimulation();
    } else if (key === "Enter" || key === "KeyP") {
      togglePause();
    } else if (key === "Space") {
      queueJump();
    } else if (key === "KeyF") {
      requestFullscreenToggle();
    } else if (key === "KeyC" || key === "KeyB" || key === "ArrowDown") {
      toggleCrouchOrSlide();
    }
  });

  window.addEventListener("keyup", (event) => {
    const key = normalizedInputKey(event);
    state.keys.delete(key);
  });

  window.addEventListener("mousedown", (event) => {
    if (event.button === 2) {
      state.keys.add("MouseRight");
    }
  });

  window.addEventListener("mouseup", (event) => {
    if (event.button === 2) {
      state.keys.delete("MouseRight");
    }
  });

  canvas.addEventListener("contextmenu", (event) => {
    event.preventDefault();
  });

  document.addEventListener("fullscreenchange", () => {
    resizeCanvas();
    render();
  });

  window.addEventListener("resize", () => {
    resizeCanvas();
    render();
  });

  startBtn.addEventListener("click", () => {
    startSimulation();
  });

  let lastFrameMs = performance.now();
  function frame(now) {
    const dt = Math.min(0.05, (now - lastFrameMs) / 1000);
    lastFrameMs = now;
    if (state.mode === "playing") {
      update(dt);
    }
    render();
    requestAnimationFrame(frame);
  }

  function renderGameToText() {
    const p = state.player;
    const payload = {
      coordinate_system: "origin=(world left, ground), x+ right, y+ up, units=meters",
      mode: state.mode,
      elapsed_time_sec: Number(state.elapsedTimeSec.toFixed(2)),
      player: {
        x: Number(p.x.toFixed(3)),
        y: Number(p.y.toFixed(3)),
        vx: Number(p.vx.toFixed(3)),
        vy: Number(p.vy.toFixed(3)),
        width: p.width,
        height: Number((p.crouched ? p.crouchHeight : p.standingHeight).toFixed(3)),
        on_ground: p.onGround,
        facing: p.facing > 0 ? "right" : "left",
        movement_state: p.movementState,
      },
      resources: {
        stamina: Number(p.stamina.toFixed(2)),
        energy: Number(p.energy.toFixed(2)),
      },
      timers: {
        slide_remaining_sec: Number(p.slideRemaining.toFixed(3)),
        slide_cooldown_sec: Number(p.slideCooldownRemaining.toFixed(3)),
      },
      world: {
        width_meters: WORLD.widthMeters,
        camera_x: Number(state.cameraX.toFixed(3)),
      },
      entities: obstacles.map((ob) => ({
        id: ob.id,
        type: "obstacle",
        x: ob.x,
        y: ob.y,
        width: ob.width,
        height: ob.height,
      })),
    };
    return JSON.stringify(payload, null, 2);
  }

  window.render_game_to_text = renderGameToText;
  window.advanceTime = (ms) => {
    const steps = Math.max(1, Math.round(ms / (1000 / 60)));
    for (let i = 0; i < steps; i += 1) {
      update(1 / 60);
    }
    render();
  };

  resizeCanvas();
  render();
  requestAnimationFrame(frame);
})();
