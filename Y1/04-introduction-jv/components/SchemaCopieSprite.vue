<script setup lang="ts">
/**
 * Lunar Lander, étape 7 : copier un sprite copie la carte, pas l'image.
 *   steps ≥ 1 : le sprite de la liste et son image, dans le tas
 *   steps ≥ 2 : la photocopie star, avec sa copie de la carte
 *   steps ≥ 3 : clean() détruit l'image pour tout le monde
 *
 *   <SchemaCopieSprite :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const sprites = [
  { y: 20,  n: 'stars[0]', s: 'l\'étoile de la liste', min: 1 },
  { y: 150, n: 'star', s: 'sa photocopie', min: 2 },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 290" role="img" aria-label="Deux sprites, deux cartes, une seule image dans le tas">
    <defs>
      <marker id="cs-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>
    <rect x="470" y="20" width="250" height="215" style="fill: #eef3f8" />
    <text class="cap" x="486" y="42" style="fill: var(--ndp-blue)">le tas</text>

    <g v-for="(s, i) in sprites" :key="s.n" class="st" :class="{ off: steps < s.min }">
      <rect class="box" x="40" :y="s.y" width="230" height="85" :style="i ? 'stroke-dasharray: 6 4' : ''" />
      <text class="mono" x="55" :y="s.y + 22" style="font-size: 15px; font-weight: 700">{{ s.n }}</text>
      <text class="sub" x="255" :y="s.y + 21" text-anchor="end">{{ s.s }}</text>
      <text class="mono" x="55" :y="s.y + 44" style="font-size: 13px">x, y, w, h</text>
      <rect class="box" x="52" :y="s.y + 53" width="90" height="23" rx="4" style="stroke: var(--ndp-orange)" />
      <text class="mono" x="97" :y="s.y + 69" text-anchor="middle" style="font-size: 13px">texture</text>
      <path class="arr" :d="`M142 ${s.y + 65} L546 ${i ? 148 : 112}`" marker-end="url(#cs-head)" />
    </g>

    <g class="st" :class="{ off: steps < 1 }">
      <rect class="box" x="552" y="85" width="90" height="90" :style="steps >= 3 ? 'stroke: #D62828; stroke-dasharray: 5 5' : ''" />
      <path v-if="steps < 3" d="M597 103 V157 M570 130 H624 M578 111 L616 149 M616 111 L578 149" style="stroke: #E0B000; stroke-width: 5; fill: none" />
      <text v-else class="cap" x="597" y="135" text-anchor="middle" style="fill: #D62828; font-weight: 800">détruite</text>
      <text class="sub" x="597" y="198" text-anchor="middle">une seule image</text>
    </g>

    <text class="cap st" :class="{ off: steps < 3 }" x="380" y="275" text-anchor="middle" style="fill: #D62828; font-weight: 800; font-size: 15px">star.clean() : les deux cartes sont périmées</text>
  </svg>
</template>
