<script setup lang="ts">
/**
 * Le trajet d'un sommet : objet → monde → vue → clip → NDC → pixels.
 * Une boîte de plus par clic si on branche :steps="$clicks" (0 à 5).
 *
 *   <SchemaPipeline :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const W = 150
const H = 62
const noeuds = [
  { x: 20,  y: 10,  t: 'objet',  s: 'autour de son centre' },
  { x: 305, y: 10,  t: 'monde',  s: 'placé dans la scène' },
  { x: 590, y: 10,  t: 'vue',    s: 'vu par la caméra' },
  { x: 20,  y: 178, t: 'clip',   s: 'x, y, z et w' },
  { x: 305, y: 178, t: 'NDC',    s: 'entre −1 et 1' },
  { x: 590, y: 178, t: 'pixels', s: 'dans la fenêtre' },
]
// flèche i : du nœud i au nœud i + 1 (la 3e, PROJECTION, change de ligne)
const fleches = [
  { d: 'M176 41 H297',  lx: 237, ly: 33,  l: 'MODEL' },
  { d: 'M461 41 H582',  lx: 522, ly: 33,  l: 'VIEW' },
  { d: 'M665 78 V125 H95 V170', lx: 380, ly: 117, l: 'PROJECTION' },
  { d: 'M176 209 H297', lx: 237, ly: 201, l: '÷ w' },
  { d: 'M461 209 H582', lx: 522, ly: 201, l: 'viewport' },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 250" role="img" aria-label="Le trajet d'un sommet, de l'objet aux pixels">
    <defs>
      <marker id="pipe-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path class="head" d="M0 0 L10 5 L0 10 z" />
      </marker>
    </defs>

    <g v-for="(f, i) in fleches" :key="f.l" class="st" :class="{ off: steps < i + 1 }">
      <path class="arr" :d="f.d" marker-end="url(#pipe-head)" />
      <text class="lab" :x="f.lx" :y="f.ly" text-anchor="middle">{{ f.l }}</text>
    </g>

    <g v-for="(n, i) in noeuds" :key="n.t" class="st" :class="{ off: steps < i }">
      <rect class="box" :x="n.x" :y="n.y" :width="W" :height="H" rx="3" />
      <text class="t" :x="n.x + W / 2" :y="n.y + 28" text-anchor="middle">{{ n.t }}</text>
      <text class="sub" :x="n.x + W / 2" :y="n.y + 47" text-anchor="middle">{{ n.s }}</text>
    </g>
  </svg>
</template>
