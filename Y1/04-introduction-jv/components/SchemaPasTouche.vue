<script setup lang="ts">
/**
 * Pong, étape 5 : les quatre cas où deux rectangles ne se touchent pas.
 *   steps ≥ 1 à 4 : un cas par clic
 *   steps ≥ 5     : aucun des quatre, donc ils se touchent
 *
 *   <SchemaPasTouche :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

// a : raquette (30 × 70), b : balle (24 × 24) ; positions dans une case de 150 × 190
const A = { x: 60, y: 55, w: 30, h: 70 }
const cas = [
  { b: { x: 108, y: 78 },  l: 'à droite',    c: 'b.x > a.x + a.w', trait: 'v', p: A.x + A.w },
  { b: { x: 18,  y: 78 },  l: 'à gauche',    c: 'b.x + b.w < a.x', trait: 'v', p: A.x },
  { b: { x: 63,  y: 143 }, l: 'en dessous',  c: 'b.y > a.y + a.h', trait: 'h', p: A.y + A.h },
  { b: { x: 63,  y: 14 },  l: 'au-dessus',   c: 'b.y + b.h < a.y', trait: 'h', p: A.y },
  { b: { x: 80,  y: 66 },  l: 'ça touche !', c: 'aucun des quatre', trait: '', p: 0 },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 240" role="img" aria-label="b est à droite, à gauche, en dessous ou au-dessus de a ; sinon ils se touchent">
    <g v-for="(k, i) in cas" :key="k.l" class="st" :class="{ off: steps < i + 1 }" :transform="`translate(${i * 152}, 0)`">
      <line v-if="k.trait === 'v'" class="ghost" :x1="k.p" y1="8" :x2="k.p" y2="180" />
      <line v-if="k.trait === 'h'" class="ghost" x1="8" :y1="k.p" x2="142" :y2="k.p" />
      <rect class="box" :x="A.x" :y="A.y" :width="A.w" :height="A.h" style="fill: #e4e4e4" />
      <text class="cap" :x="A.x + 11" :y="A.y + 56">a</text>
      <rect :x="k.b.x" :y="k.b.y" width="24" height="24" style="fill: var(--ndp-orange)" />
      <text class="num" :x="k.b.x + 12" :y="k.b.y + 17" text-anchor="middle">b</text>
      <text class="cap" x="75" y="203" text-anchor="middle"
        :style="i === 4 ? 'fill: var(--ndp-orange); font-weight: 800' : ''">{{ k.l }}</text>
      <text :class="i === 4 ? 'sub' : 'mono'" x="75" y="224" text-anchor="middle">{{ k.c }}</text>
    </g>
  </svg>
</template>
