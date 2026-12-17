<script setup lang="ts">
/**
 * Lunar Lander, étape 11 : trois façons de rater, une de réussir.
 *   un cas par clic
 *
 *   <SchemaAlunissage :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

// BASE_URL : la leçon publiée vit dans un sous-dossier
const base = import.meta.env.BASE_URL

const cas = [
  { dx: 45, a: 0,  v: 22, l: 'à côté',     c: 'pas entièrement dessus', ok: false },
  { dx: 0,  a: 0,  v: 62, l: 'trop vite',  c: 'vy ≥ 1', ok: false },
  { dx: 0,  a: 28, v: 22, l: 'penchée',    c: 'angle hors de -10 à 10', ok: false },
  { dx: 0,  a: 4,  v: 22, l: 'réussi !',   c: 'les trois à la fois', ok: true },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 260" role="img" aria-label="À côté, trop vite ou penchée : crash. Sur la base, lente et droite : réussi">
    <defs>
      <marker id="al-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto"><path class="head" d="M0 0L10 5L0 10z" /></marker>
    </defs>
    <g v-for="(k, i) in cas" :key="k.l" class="st" :class="{ off: steps < i + 1 }" :transform="`translate(${i * 190}, 0)`">
      <image :href="`${base}ressources/lunar_images/probe.png`" :x="58 + k.dx" y="102" width="64" height="64"
        :transform="`rotate(${k.a} ${90 + k.dx} 134)`" style="filter: invert(1)" />
      <path class="arr" :d="`M${90 + k.dx} ${90 - k.v} L${90 + k.dx} 92`" marker-end="url(#al-head)" />
      <rect x="30" y="168" width="120" height="26" :style="{ fill: k.ok ? '#2A9D4A' : '#D62828' }" />
      <text class="cap" x="90" y="222" text-anchor="middle" :style="{ fill: k.ok ? '#2A9D4A' : '#D62828', fontWeight: 800, fontSize: '16px' }">{{ k.l }}</text>
      <text class="sub" x="90" y="242" text-anchor="middle" style="font-size: 12px">{{ k.c }}</text>
    </g>
  </svg>
</template>
