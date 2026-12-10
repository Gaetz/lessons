<script setup lang="ts">
/**
 * Bloc 4, étapes U3-U5 : la hiérarchie de l'horloge, et ce qu'elle veut dire
 * en matrices. Chaque enfant est placé DANS le repère de son parent.
 *   steps ≥ 1 : le cadran
 *   steps ≥ 2 : les douze heures
 *   steps ≥ 3 : les pivots et leurs aiguilles
 *   steps ≥ 4 : la matrice d'une aiguille dans le monde
 *
 *   <SchemaHierarchie :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const Y0 = 34, DY = 25
const LIGNES = [
  { t: 'Clock',                  n: 0, s: 0 },
  { t: 'Face',                   n: 1, s: 1 },
  { t: 'Hour Indicator 1 … 12',  n: 1, s: 2, x: '× 12' },
  { t: 'Hours Arm Pivot',        n: 1, s: 3 },
  { t: 'Hours Arm',              n: 2, s: 3 },
  { t: 'Minutes Arm Pivot',      n: 1, s: 3 },
  { t: 'Minutes Arm',            n: 2, s: 3 },
  { t: 'Seconds Arm Pivot',      n: 1, s: 3, o: true },
  { t: 'Seconds Arm',            n: 2, s: 3, o: true },
].map((l, i) => ({ ...l, y: Y0 + i * DY, x0: 30 + l.n * 26 }))
</script>

<template>
  <svg class="sch" viewBox="0 0 760 270" role="img" aria-label="La hiérarchie de l'horloge et la matrice d'une aiguille">
    <!-- l'arbre -->
    <g v-for="(l, i) in LIGNES" :key="i" class="st" :class="{ off: steps < l.s }">
      <!-- trait vers le parent -->
      <path v-if="l.n > 0" class="thin" :d="`M${l.x0 - 20} ${l.y - DY + 6} V${l.y - 4} H${l.x0 - 6}`" />
      <rect :x="l.x0 - 4" :y="l.y - 14" width="9" height="9" rx="1.5"
        :style="l.n === 0 ? 'fill: var(--ndp-ink)' : 'fill: #fff; stroke: var(--ndp-ink); stroke-width: 1.2'" />
      <text class="cap" :x="l.x0 + 12" :y="l.y - 5"
        :style="l.o && steps >= 4 ? 'fill: var(--ndp-orange); font-weight: 800' : ''">{{ l.t }}</text>
      <text v-if="l.x" class="sub" :x="l.x0 + 170" :y="l.y - 5">{{ l.x }}</text>
    </g>

    <!-- la matrice d'une aiguille -->
    <g class="st" :class="{ off: steps < 4 }">
      <text class="lab" x="330" y="40">LA SECONDS ARM DANS LE MONDE</text>
      <g style="font-family: 'JetBrains Mono', monospace">
        <rect class="box" x="330" y="58" width="90" height="40" rx="3" />
        <text class="mono" x="375" y="83" text-anchor="middle">Clock</text>
        <text class="t" x="430" y="84" text-anchor="middle">·</text>
        <rect class="box" x="440" y="58" width="160" height="40" rx="3" style="stroke: var(--ndp-orange); stroke-width: 2" />
        <text class="mono" x="520" y="83" text-anchor="middle">Seconds Arm Pivot</text>
        <text class="t" x="610" y="84" text-anchor="middle">·</text>
        <rect class="box" x="620" y="58" width="120" height="40" rx="3" />
        <text class="mono" x="680" y="83" text-anchor="middle">Seconds Arm</text>
      </g>
      <text class="sub" x="375" y="116" text-anchor="middle">tout l'objet</text>
      <text class="sub" x="520" y="116" text-anchor="middle">tourne, en (0, 0, 0)</text>
      <text class="sub" x="680" y="116" text-anchor="middle">décalée de 1.25 en Y</text>

      <text class="cap" x="330" y="160">Chaque Transform est une matrice model ;</text>
      <text class="cap" x="330" y="180">un enfant multiplie celle de son parent.</text>
      <text class="cap" x="330" y="214">Le pivot tourne, l'aiguille décalée dedans suit :</text>
      <text class="cap" x="330" y="234">c'est R · T, la rotation autour de l'origine (étape 0B).</text>
    </g>
  </svg>
</template>
