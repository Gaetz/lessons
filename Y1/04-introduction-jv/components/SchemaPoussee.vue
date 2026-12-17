<script setup lang="ts">
/**
 * Lunar Lander, étape 9 : la poussée se partage entre le haut et le côté.
 * Les deux parts sont calculées avec le cosinus et le sinus de l'angle.
 *   steps 0 ou 1 : sonde droite (0°)
 *   steps 2      : couchée (90°)
 *   steps 3      : un peu penchée (30°)
 *   steps ≥ 4    : 60°
 *
 *   <SchemaPoussee :steps="$clicks" />
 */
import { computed } from 'vue'
const props = withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

// BASE_URL : la leçon publiée vit dans un sous-dossier
const base = import.meta.env.BASE_URL

const O = { x: 250, y: 255 }
const L = 200
const angle = computed(() => [0, 0, 90, 30, 60][Math.min(props.steps, 4)])
const rad = computed(() => angle.value * Math.PI / 180)
const haut = computed(() => Math.cos(rad.value))
const cote = computed(() => Math.sin(rad.value))
const bout = computed(() => ({ x: O.x + L * cote.value, y: O.y - L * haut.value }))
const fr = (v: number) => (Math.abs(v) < 0.005 ? '0' : Math.abs(v - 1) < 0.005 ? '1' : v.toFixed(2).replace('.', ','))
// arc de l'angle, rayon 60
const arc = computed(() => `M${O.x} ${O.y - 60} A60 60 0 0 1 ${O.x + 60 * cote.value} ${O.y - 60 * haut.value}`)
</script>

<template>
  <svg class="sch" viewBox="0 0 760 310" role="img" :aria-label="`Sonde à ${angle} degrés : part vers le haut ${fr(haut)}, part vers le côté ${fr(cote)}`">
    <defs>
      <marker id="po-o" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="4" markerHeight="4" orient="auto"><path d="M0 0L10 5L0 10z" style="fill: var(--ndp-orange)" /></marker>
      <marker id="po-b" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="4" markerHeight="4" orient="auto"><path d="M0 0L10 5L0 10z" style="fill: var(--ndp-blue)" /></marker>
    </defs>

    <line class="ghost" :x1="O.x" :y1="O.y" :x2="O.x" y2="30" />
    <path v-if="angle > 0" class="line" :d="arc" />

    <line v-if="haut > 0.01" :x1="O.x" :y1="O.y" :x2="O.x" :y2="bout.y" style="stroke: var(--ndp-blue); stroke-width: 5" marker-end="url(#po-b)" />
    <line v-if="cote > 0.01" :x1="O.x" :y1="bout.y" :x2="bout.x" :y2="bout.y" style="stroke: var(--ndp-blue); stroke-width: 5" marker-end="url(#po-b)" />
    <line v-if="angle > 0 && angle < 90" :x1="O.x" :y1="O.y" :x2="bout.x" :y2="bout.y" style="stroke: var(--ndp-orange); stroke-width: 5" marker-end="url(#po-o)" />

    <image :href="`${base}ressources/lunar_images/probe-flame.png`" :x="O.x - 32" :y="O.y - 32" width="64" height="64"
      :transform="`rotate(${angle} ${O.x} ${O.y})`" style="filter: invert(1) hue-rotate(180deg)" />

    <text class="t" x="520" y="90" style="font-size: 24px">angle : {{ angle }}°</text>
    <text class="cap" x="520" y="140" style="font-size: 16px; fill: var(--ndp-blue)">vers le haut</text>
    <text class="mono" x="520" y="163" style="font-size: 17px">cos = {{ fr(haut) }}</text>
    <text class="cap" x="520" y="205" style="font-size: 16px; fill: var(--ndp-blue)">vers la droite</text>
    <text class="mono" x="520" y="228" style="font-size: 17px">sin = {{ fr(cote) }}</text>
  </svg>
</template>
