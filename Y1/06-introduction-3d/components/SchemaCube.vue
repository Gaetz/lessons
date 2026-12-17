<script setup lang="ts">
/**
 * Étape 0A : les 8 sommets numérotés du cube (vue oblique), puis
 * l'affichage naïf qui oublie z — les sommets avant et arrière se
 * superposent. Clic 1 : le panneau de droite.
 *
 *   <SchemaCube :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

// Vue oblique : z vers nous = vers le bas à gauche (comme le schéma ASCII du code).
const S = 70, D = 28, CX = 190, CY = 150
const P = [
  [-1, -1, 1], [1, -1, 1], [-1, 1, 1], [1, 1, 1],
  [-1, -1, -1], [1, -1, -1], [-1, 1, -1], [1, 1, -1],
].map(([x, y, z]) => ({ x: CX + S * x - D * z, y: CY - S * y + D * z, z }))

const ARETES = [
  [0, 1], [1, 3], [3, 2], [2, 0],
  [4, 5], [5, 7], [7, 6], [6, 4],
  [0, 4], [1, 5], [2, 6], [3, 7],
]
// le sommet 4 (arrière bas gauche) est caché : ses arêtes en pointillé
const cachee = (a: number, b: number) => a === 4 || b === 4

// décalage des numéros, choisi à la main pour éviter les arêtes
const DECALAGES = [
  [-14, 18], [10, 20], [-14, -6], [16, 18],
  [-14, 18], [14, 20], [-12, -8], [14, -8],
]
const etiquette = (i: number) => ({ x: P[i].x + DECALAGES[i][0], y: P[i].y + DECALAGES[i][1] })

// affichage naïf : un carré, deux numéros par coin
const NX = 540, NY = 150
const coins = [
  { x: NX - S, y: NY + S, l: '0 · 4' }, { x: NX + S, y: NY + S, l: '1 · 5' },
  { x: NX - S, y: NY - S, l: '2 · 6' }, { x: NX + S, y: NY - S, l: '3 · 7' },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Le cube et ses huit sommets numérotés, puis sa vue naïve">
    <defs>
      <marker id="cube-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path class="head" d="M0 0 L10 5 L0 10 z" />
      </marker>
    </defs>

    <!-- repère -->
    <g>
      <line class="ax-x" x1="30" y1="70" x2="72" y2="70" />
      <line class="ax-y" x1="30" y1="70" x2="30" y2="28" />
      <line class="ax-z" x1="30" y1="70" x2="10" y2="90" />
      <text class="lab tx" x="78" y="74">X</text>
      <text class="lab ty" x="25" y="22">Y</text>
      <text class="lab tz" x="2" y="104">Z</text>
    </g>

    <!-- le cube -->
    <line v-for="([a, b], i) in ARETES" :key="i"
      :class="cachee(a, b) ? 'ghost' : 'line'"
      :x1="P[a].x" :y1="P[a].y" :x2="P[b].x" :y2="P[b].y" />

    <circle :cx="CX" :cy="CY" r="3.5" class="dot" />
    <text class="sub" :x="CX" :y="CY + 20" text-anchor="middle">(0, 0, 0)</text>

    <g v-for="(p, i) in P" :key="'s' + i">
      <circle :cx="p.x" :cy="p.y" r="4" class="dot" />
      <text class="lab" :x="etiquette(i).x" :y="etiquette(i).y" text-anchor="middle">{{ i }}</text>
    </g>

    <text class="cap" :x="CX" y="292" text-anchor="middle">8 sommets autour du centre de l'objet</text>

    <!-- affichage naïf -->
    <g class="st" :class="{ off: steps < 1 }">
      <path class="arr" d="M352 150 H430" marker-end="url(#cube-head)" />
      <text class="lab" x="391" y="140" text-anchor="middle">on oublie z</text>

      <rect class="line" :x="NX - S" :y="NY - S" :width="2 * S" :height="2 * S" />
      <g v-for="c in coins" :key="c.l">
        <circle :cx="c.x" :cy="c.y" r="4" class="dot" />
        <text class="lab" :x="c.x" :y="c.y + (c.y > NY ? 20 : -10)" text-anchor="middle">{{ c.l }}</text>
      </g>
      <text class="cap" :x="NX" y="292" text-anchor="middle">un carré : l'avant et l'arrière se superposent</text>
    </g>
  </svg>
</template>
