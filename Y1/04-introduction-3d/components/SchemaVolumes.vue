<script setup lang="ts">
/**
 * Étape 0D : perspective contre orthographique, vue de côté.
 * Deux cubes identiques, l'un proche, l'autre loin.
 *   steps ≥ 1 : perspective, les rayons convergent vers la caméra
 *   steps ≥ 2 : orthographique, les rayons sont parallèles
 *
 *   <SchemaVolumes :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const Y = 130   // axe optique
const DH = 25   // demi-hauteur des cubes

// perspective
const EYE = 30, NEAR = 100, FAR = 350
const PC = [170, 300]  // centres des cubes
const ouverture = 95   // demi-hauteur du volume au plan lointain
const yNear = (ouverture * (NEAR - EYE)) / (FAR - EYE)
const img = (x: number) => (DH * (NEAR - EYE)) / (x - EYE)

// orthographique
const OX0 = 420, OX1 = 740, OSCREEN = 440
const OC = [540, 680]
const OH = 60
</script>

<template>
  <svg class="sch" viewBox="0 0 760 260" role="img" aria-label="Projection perspective et projection orthographique">
    <!-- perspective -->
    <g class="st" :class="{ off: steps < 1 }">
      <text class="t" :x="(EYE + FAR) / 2" y="20" text-anchor="middle">perspective</text>
      <path :d="`M${EYE} ${Y} L${FAR} ${Y - ouverture} L${FAR} ${Y + ouverture} Z`" style="fill: var(--ndp-blue); opacity: .08" />
      <line class="thin" :x1="EYE" :y1="Y" :x2="FAR" :y2="Y - ouverture" />
      <line class="thin" :x1="EYE" :y1="Y" :x2="FAR" :y2="Y + ouverture" />
      <circle :cx="EYE" :cy="Y" r="5" fill="#000" />
      <line class="line" :x1="NEAR" :y1="Y - yNear" :x2="NEAR" :y2="Y + yNear" />

      <!-- rayons d'abord : le cube proche cache une partie du rayon lointain -->
      <g v-for="(c, i) in PC" :key="'pr' + i">
        <line :x1="EYE" :y1="Y" :x2="c - DH" :y2="Y - DH" style="stroke: var(--ndp-orange); stroke-width: 1" />
        <line :x1="EYE" :y1="Y" :x2="c - DH" :y2="Y + DH" style="stroke: var(--ndp-orange); stroke-width: 1" />
      </g>
      <g v-for="(c, i) in PC" :key="'pc' + i">
        <rect class="line" :x="c - DH" :y="Y - DH" :width="2 * DH" :height="2 * DH" style="fill: var(--ndp-sand)" />
        <line :x1="NEAR + i * 7" :y1="Y - img(c - DH)" :x2="NEAR + i * 7" :y2="Y + img(c - DH)"
          style="stroke: var(--ndp-orange); stroke-width: 5" />
      </g>
      <text class="cap" :x="(EYE + FAR) / 2" y="250" text-anchor="middle">loin = petit</text>
    </g>

    <!-- orthographique -->
    <g class="st" :class="{ off: steps < 2 }">
      <text class="t" :x="(OX0 + OX1) / 2" y="20" text-anchor="middle">orthographique</text>
      <rect :x="OX0" :y="Y - OH" :width="OX1 - OX0" :height="2 * OH" style="fill: var(--ndp-blue); opacity: .08" />
      <line class="thin" :x1="OX0" :y1="Y - OH" :x2="OX1" :y2="Y - OH" />
      <line class="thin" :x1="OX0" :y1="Y + OH" :x2="OX1" :y2="Y + OH" />
      <line class="line" :x1="OSCREEN" :y1="Y - OH" :x2="OSCREEN" :y2="Y + OH" />

      <g v-for="(c, i) in OC" :key="'or' + i">
        <line :x1="OSCREEN" :y1="Y - DH" :x2="c - DH" :y2="Y - DH" style="stroke: var(--ndp-orange); stroke-width: 1" />
        <line :x1="OSCREEN" :y1="Y + DH" :x2="c - DH" :y2="Y + DH" style="stroke: var(--ndp-orange); stroke-width: 1" />
      </g>
      <rect v-for="(c, i) in OC" :key="'oc' + i" class="line"
        :x="c - DH" :y="Y - DH" :width="2 * DH" :height="2 * DH" style="fill: var(--ndp-sand)" />
      <line :x1="OSCREEN" :y1="Y - DH" :x2="OSCREEN" :y2="Y + DH" style="stroke: var(--ndp-orange); stroke-width: 5" />
      <text class="cap" :x="(OX0 + OX1) / 2" y="250" text-anchor="middle">loin = même taille (w vaut 1)</text>
    </g>
  </svg>
</template>
