<script setup lang="ts">
/**
 * Étape 1C, la face avant du cube : FACES[0] = {0, 1, 3, 2}.
 *   steps ≥ 1 : le carré coupé en deux triangles, sens anti-horaire
 *   steps ≥ 2 : un coin = trois sommets (un par face et par couleur)
 *
 *   <SchemaTriangles :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

// face avant vue de face : 0 bas gauche, 1 bas droit, 3 haut droit, 2 haut gauche
const Q = {
  s0: { x: 60,  y: 240 },
  s1: { x: 270, y: 240 },
  s3: { x: 270, y: 40 },
  s2: { x: 60,  y: 40 },
}
const tri1 = `${Q.s0.x},${Q.s0.y} ${Q.s1.x},${Q.s1.y} ${Q.s3.x},${Q.s3.y}`
const tri2 = `${Q.s0.x},${Q.s0.y} ${Q.s3.x},${Q.s3.y} ${Q.s2.x},${Q.s2.y}`

// arc tracé dans le sens anti-horaire à l'écran, de a0 à a1 (degrés, y vers le haut)
const arc = (cx: number, cy: number, r: number, a0: number, a1: number) => {
  const p = (a: number) => `${(cx + r * Math.cos(a * Math.PI / 180)).toFixed(1)} ${(cy - r * Math.sin(a * Math.PI / 180)).toFixed(1)}`
  return `M${p(a0)} A${r} ${r} 0 ${a1 - a0 > 180 ? 1 : 0} 0 ${p(a1)}`
}

// petit cube oblique pour le coin 3 (avant haut droit)
const F = { x: 430, y: 110, c: 100, d: 32 }
const avant  = `${F.x},${F.y} ${F.x + F.c},${F.y} ${F.x + F.c},${F.y + F.c} ${F.x},${F.y + F.c}`
const haut   = `${F.x},${F.y} ${F.x + F.c},${F.y} ${F.x + F.c + F.d},${F.y - F.d} ${F.x + F.d},${F.y - F.d}`
const droite = `${F.x + F.c},${F.y} ${F.x + F.c + F.d},${F.y - F.d} ${F.x + F.c + F.d},${F.y + F.c - F.d} ${F.x + F.c},${F.y + F.c}`
const coin = { x: F.x + F.c, y: F.y }

// couleurs des faces, celles du code (COULEURS_FACES)
const BLEU = 'rgb(77,153,255)', ORANGE = 'rgb(255,128,0)', VERT = 'rgb(77,255,77)'
const copies = [
  { y: 70,  c: BLEU,   l: 'avant' },
  { y: 130, c: ORANGE, l: 'haut' },
  { y: 190, c: VERT,   l: 'droite' },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 290" role="img" aria-label="Un carré en deux triangles, et un coin dupliqué en trois sommets">
    <defs>
      <marker id="tri-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path class="head" d="M0 0 L10 5 L0 10 z" />
      </marker>
    </defs>

    <!-- le carré -->
    <polygon class="st" :class="{ off: steps < 1 }" :points="tri1" style="fill: var(--ndp-sand)" />
    <polygon class="st" :class="{ off: steps < 1 }" :points="tri2" style="fill: var(--ndp-blue); opacity: .15" />
    <rect class="line" :x="Q.s2.x" :y="Q.s2.y" :width="Q.s1.x - Q.s0.x" :height="Q.s0.y - Q.s2.y" />

    <g class="st" :class="{ off: steps < 1 }">
      <line class="line" :x1="Q.s0.x" :y1="Q.s0.y" :x2="Q.s3.x" :y2="Q.s3.y" style="stroke-dasharray: 5 4" />
      <text class="cap" x="205" y="205" text-anchor="middle">0 → 1 → 3</text>
      <text class="cap" x="118" y="122" text-anchor="middle">0 → 3 → 2</text>
      <!-- sens anti-horaire -->
      <path class="arr" :d="arc(215, 160, 18, -60, 220)" marker-end="url(#tri-head)" />
      <path class="arr" :d="arc(110, 80, 18, -60, 220)" marker-end="url(#tri-head)" style="stroke: var(--ndp-blue)" />
    </g>

    <g v-for="(p, k) in Q" :key="k">
      <circle :cx="p.x" :cy="p.y" r="11" class="dot" />
      <text class="num" :x="p.x" :y="p.y + 4" text-anchor="middle">{{ k.slice(1) }}</text>
    </g>
    <text class="cap" x="165" y="280" text-anchor="middle">face avant : deux triangles, sens anti-horaire</text>

    <!-- un coin, trois sommets -->
    <g class="st" :class="{ off: steps < 2 }">
      <polygon class="line" :points="avant" :style="{ fill: BLEU }" />
      <polygon class="line" :points="haut" :style="{ fill: ORANGE }" />
      <polygon class="line" :points="droite" :style="{ fill: VERT }" />
      <circle :cx="coin.x" :cy="coin.y" r="6" fill="#000" />
      <text class="sub" :x="coin.x - 10" :y="coin.y - 42" text-anchor="end">coin 3</text>

      <g v-for="c in copies" :key="c.l">
        <path class="arr" :d="`M${coin.x + 44} ${coin.y} L${640 - 12} ${c.y}`" marker-end="url(#tri-head)" style="stroke-width: 1.2" />
        <circle cx="640" :cy="c.y" r="9" class="line" :style="{ fill: c.c }" />
        <text class="cap" x="656" :y="c.y + 5">3 ({{ c.l }})</text>
      </g>
      <text class="cap" x="590" y="280" text-anchor="middle">6 faces × 4 sommets = 24 sommets</text>
    </g>
  </svg>
</template>
