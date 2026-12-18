<script setup lang="ts">
/**
 * Casse-brique : le mur, ses index, et la brique sous la balle.
 *   mode="index" (étape 7)
 *     steps ≥ 1 : la grille 8 × 6 ; ≥ 2 : l'ordre de remplissage ; ≥ 3 : les index
 *   mode="balle" (étape 12)
 *     steps ≥ 1 : la grille et la balle ; ≥ 2 : la colonne ; ≥ 3 : la ligne ; ≥ 4 : l'index
 *
 *   <SchemaBriques :steps="$clicks" mode="index" />
 *
 * Balle en (360, 60) dans le jeu : colonne 3, ligne 2, index 19 — les mêmes
 * nombres que le document, que l'on parte du coin ou du centre de la balle.
 */
withDefaults(defineProps<{ steps?: number; mode?: 'index' | 'balle' }>(), { steps: 99, mode: 'index' })

const COLS = 8
const ROWS = 6
const W = 70   // largeur d'une case, pour 100 pixels de jeu
const H = 18   // hauteur d'une case, pour 25 pixels de jeu
const X0 = 150
const Y0 = 44
const TARGET = 19   // la brique sous la balle : ligne 2, colonne 3

const cells = Array.from({ length: COLS * ROWS }, (_, i) => ({
  i,
  x: X0 + (i % COLS) * W,
  y: Y0 + Math.floor(i / COLS) * H,
}))
</script>

<template>
  <svg class="sch" viewBox="0 0 760 230" role="img"
    :aria-label="mode === 'index'
      ? 'Le mur de 6 lignes et 8 colonnes, rempli ligne par ligne, et l\'index de chaque brique'
      : 'La balle est sur la brique de la ligne 2 et de la colonne 3, d\'index 19'">
    <defs>
      <marker :id="`br-${mode}`" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>

    <g class="st" :class="{ off: steps < 1 }">
      <!-- numéros de colonne -->
      <text v-for="c in COLS" :key="`c${c}`" class="sub" :x="X0 + (c - 1) * W + W / 2" :y="Y0 - 10"
        text-anchor="middle">{{ c - 1 }}</text>
      <text class="sub" :x="X0 + (COLS * W) / 2" y="18" text-anchor="middle">BRICKS_COLUMNS = 8</text>

      <!-- numéros de ligne -->
      <text v-for="r in ROWS" :key="`r${r}`" class="sub" :x="X0 - 12" :y="Y0 + (r - 1) * H + H / 2 + 4"
        text-anchor="end">{{ r - 1 }}</text>
      <text class="sub" :transform="`rotate(-90 ${X0 - 34} ${Y0 + (ROWS * H) / 2})`" :x="X0 - 34"
        :y="Y0 + (ROWS * H) / 2" text-anchor="middle">BRICKS_ROWS = 6</text>

      <!-- les briques -->
      <rect v-for="c in cells" :key="c.i" class="box" :x="c.x + 1" :y="c.y + 1" :width="W - 2" :height="H - 2"
        :style="mode === 'balle' && steps >= 4 && c.i === TARGET ? { fill: 'var(--ndp-orange)' } : undefined" />

      <!-- la colonne et la ligne, par-dessus les cases : sinon leur blanc les masque -->
      <g v-if="mode === 'balle'">
        <rect class="st" :class="{ off: steps < 2 }" :x="X0 + 3 * W" :y="Y0" :width="W" :height="ROWS * H"
          fill="var(--ndp-orange)" opacity="0.22" />
        <rect class="st" :class="{ off: steps < 3 }" :x="X0" :y="Y0 + 2 * H" :width="COLS * W" :height="H"
          fill="var(--ndp-orange)" opacity="0.22" />
      </g>
    </g>

    <!-- l'ordre de remplissage : remplacé par les index -->
    <g v-if="mode === 'index'" class="st" :class="{ off: steps < 2 || steps >= 3 }">
      <path v-for="r in 3" :key="`a${r}`" class="arr"
        :d="`M${X0 + 14} ${Y0 + (r - 1) * H + H / 2} L${X0 + COLS * W - 14} ${Y0 + (r - 1) * H + H / 2}`"
        :marker-end="`url(#br-index)`" />
      <text class="lab" :x="X0 + (COLS * W) / 2" :y="Y0 + ROWS * H + 28" text-anchor="middle">
        une ligne entière de gauche à droite, puis la suivante
      </text>
    </g>

    <!-- les index -->
    <g v-if="mode === 'index'" class="st" :class="{ off: steps < 3 }">
      <text v-for="c in cells" :key="`i${c.i}`" class="mono" :x="c.x + W / 2" :y="c.y + H / 2 + 4"
        text-anchor="middle">{{ c.i }}</text>
      <text class="lab" :x="X0 + (COLS * W) / 2" :y="Y0 + ROWS * H + 28" text-anchor="middle">
        l'index dans le vecteur, dans l'ordre de création
      </text>
    </g>

    <g v-if="mode === 'balle'" class="st" :class="{ off: steps < 1 }">
      <text v-for="c in cells" :key="`i${c.i}`" class="mono" :x="c.x + W / 2" :y="c.y + H / 2 + 4" text-anchor="middle"
        :style="steps >= 4 && c.i === TARGET ? 'fill: #fff; font-weight: 800' : 'opacity: .4'">{{ c.i }}</text>

      <!-- la balle, en (360, 60) dans le jeu -->
      <rect :x="X0 + 252" :y="Y0 + 43" width="17.5" :height="H" fill="var(--ndp-ink)" />

      <text class="cap" x="150" y="182">la balle est en (360, 60)</text>
      <text class="mono st" :class="{ off: steps < 2 }" x="150" y="202" style="font-size: 13px">
        colonne = 360 / 100 = 3
      </text>
      <text class="mono st" :class="{ off: steps < 3 }" x="150" y="220" style="font-size: 13px">
        ligne&#160;&#160;&#160;=&#160;&#160;60 /&#160;&#160;25 = 2
      </text>
      <text class="lab st" :class="{ off: steps < 4 }" x="440" y="202" style="font-size: 15px">
        index = 2 × 8 + 3 = 19
      </text>
      <text class="sub st" :class="{ off: steps < 4 }" x="440" y="220">
        une seule brique à tester, au lieu de 48
      </text>
    </g>
  </svg>
</template>
