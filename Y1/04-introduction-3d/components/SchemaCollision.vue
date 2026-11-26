<script setup lang="ts">
/**
 * Vaisseau, étape 4 : collision par distance entre les centres.
 *   steps ≥ 1 : d plus grand que le seuil, raté
 *   steps ≥ 2 : d plus petit que le seuil, touché
 *
 *   <SchemaCollision :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const SEUIL = 62
const cas = [
  { e: { x: 180, y: 115 }, t: { x: 310, y: 70 }, d: { x: 249, y: 85 },  tl: { x: 322, y: 62, a: 'start' }, ok: false, l: 'distance > seuil : raté' },
  { e: { x: 560, y: 115 }, t: { x: 592, y: 88 }, d: { x: 584, y: 116 }, tl: { x: 582, y: 72, a: 'end' },   ok: true,  l: 'distance < seuil : touché' },
]
// l'ennemi : un octaèdre vu de face, donc un losange
const losange = (x: number, y: number) => `${x},${y - 22} ${x + 16},${y} ${x},${y + 22} ${x - 16},${y}`
</script>

<template>
  <svg class="sch" viewBox="0 0 760 240" role="img" aria-label="Collision : la distance entre les centres comparée à un seuil">
    <g v-for="(c, i) in cas" :key="i" class="st" :class="{ off: steps < i + 1 }">
      <circle class="ghost" :cx="c.e.x" :cy="c.e.y" :r="SEUIL" />
      <line class="thin" :x1="c.e.x" :y1="c.e.y" :x2="c.e.x" :y2="c.e.y + SEUIL" />
      <text class="sub" :x="c.e.x + 6" :y="c.e.y + SEUIL / 2 + 14">seuil</text>

      <polygon class="line" :points="losange(c.e.x, c.e.y)" style="fill: rgb(255,51,51)" />
      <circle :cx="c.e.x" :cy="c.e.y" r="3" fill="#000" />

      <line :x1="c.e.x" :y1="c.e.y" :x2="c.t.x" :y2="c.t.y" style="stroke: var(--ndp-orange); stroke-width: 2" />
      <text class="lab" :x="c.d.x" :y="c.d.y">d</text>

      <circle :cx="c.t.x" :cy="c.t.y" r="7" style="fill: var(--ndp-gold); stroke: #000; stroke-width: 1.5" />
      <text class="sub" :x="c.tl.x" :y="c.tl.y" :text-anchor="c.tl.a">tir</text>

      <text class="cap" :x="c.e.x" y="225" text-anchor="middle"
        :style="c.ok ? 'fill: var(--ndp-orange); font-weight: 800' : ''">{{ c.l }}</text>
    </g>
  </svg>
</template>
