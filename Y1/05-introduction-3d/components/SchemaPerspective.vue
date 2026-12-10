<script setup lang="ts">
/**
 * Étape 0D : pourquoi diviser par w. Vue de côté : deux poteaux de même
 * hauteur, l'un à la distance w, l'autre à 2w. Sur l'écran, le second
 * est deux fois plus petit.
 *   steps ≥ 1 : poteau proche · ≥ 2 : poteau lointain · ≥ 3 : la formule
 *
 *   <SchemaPerspective :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const OEIL = { x: 60, y: 160 }   // la caméra ; l'axe optique est horizontal
const ECRAN = 160                // x du plan de l'écran
const H = 90                     // hauteur des deux poteaux
const P1 = 330                   // distance w
const P2 = 600                   // distance 2w (P2 - OEIL = 2 × (P1 - OEIL))

// hauteur de l'image d'un poteau situé en x, sur le plan de l'écran
const image = (x: number) => (H * (ECRAN - OEIL.x)) / (x - OEIL.x)
const h1 = image(P1)
const h2 = image(P2)
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Deux objets de même taille, l'un deux fois plus loin, paraissent deux fois plus petits">
    <!-- axe optique, œil, écran -->
    <line class="thin" :x1="OEIL.x" :y1="OEIL.y" x2="740" :y2="OEIL.y" />
    <circle :cx="OEIL.x" :cy="OEIL.y" r="6" fill="#000" />
    <text class="sub" :x="OEIL.x" :y="OEIL.y + 24" text-anchor="middle">caméra</text>
    <line class="line" :x1="ECRAN" y1="40" :x2="ECRAN" y2="200" />
    <text class="sub" :x="ECRAN" y="30" text-anchor="middle">écran</text>

    <!-- poteau proche -->
    <g class="st" :class="{ off: steps < 1 }">
      <rect :x="P1 - 7" :y="OEIL.y - H" width="14" :height="H" style="fill: var(--ndp-orange)" />
      <line class="thin" :x1="OEIL.x" :y1="OEIL.y" :x2="P1" :y2="OEIL.y - H" style="stroke: var(--ndp-orange)" />
      <line :x1="ECRAN" :y1="OEIL.y" :x2="ECRAN" :y2="OEIL.y - h1" style="stroke: var(--ndp-orange); stroke-width: 6" />
      <line class="thin" :x1="OEIL.x" y1="232" :x2="P1" y2="232" />
      <text class="lab" :x="(OEIL.x + P1) / 2" y="226" text-anchor="middle">distance w</text>
    </g>

    <!-- poteau lointain -->
    <g class="st" :class="{ off: steps < 2 }">
      <rect :x="P2 - 7" :y="OEIL.y - H" width="14" :height="H" style="fill: var(--ndp-blue)" />
      <line class="thin" :x1="OEIL.x" :y1="OEIL.y" :x2="P2" :y2="OEIL.y - H" style="stroke: var(--ndp-blue)" />
      <line :x1="ECRAN + 8" :y1="OEIL.y" :x2="ECRAN + 8" :y2="OEIL.y - h2" style="stroke: var(--ndp-blue); stroke-width: 6" />
      <line class="thin" :x1="OEIL.x" y1="262" :x2="P2" y2="262" />
      <text class="lab" :x="(OEIL.x + P2) / 2" y="256" text-anchor="middle" style="fill: var(--ndp-blue)">distance 2w</text>
      <text class="sub" :x="P2 - 14" :y="OEIL.y - H / 2" text-anchor="end">même hauteur</text>
    </g>

    <!-- la formule -->
    <g class="st" :class="{ off: steps < 3 }">
      <rect class="box" x="400" y="16" width="250" height="44" rx="3" />
      <text class="mono" x="525" y="43" text-anchor="middle" style="font-size: 15px; font-weight: 700">y_écran = y / w</text>
    </g>
  </svg>
</template>
