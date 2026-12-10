<script setup lang="ts">
/**
 * Étape 1D : normales et éclairage.
 *   steps 0  : trois faces de la même couleur, le cube paraît plat
 *   steps ≥ 1 : les normales, perpendiculaires aux faces
 *   steps ≥ 2 : la lumière ; chaque face s'assombrit selon l'angle
 *               entre sa normale et la direction de la lumière
 *
 * La lumière est en haut et devant (vers le bas à gauche dans cette vue
 * oblique) : la face avant la regarde le plus, puis le haut, puis la
 * droite — le même classement que dans le programme, cube au repos.
 *
 *   <SchemaNormales :steps="$clicks" />
 */
import { computed } from 'vue'

const props = withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

// cube oblique : z vers nous = vers le bas à gauche
const F = { x: 250, y: 120, c: 140, d: 50 }
const avant  = `${F.x},${F.y} ${F.x + F.c},${F.y} ${F.x + F.c},${F.y + F.c} ${F.x},${F.y + F.c}`
const haut   = `${F.x},${F.y} ${F.x + F.c},${F.y} ${F.x + F.c + F.d},${F.y - F.d} ${F.x + F.d},${F.y - F.d}`
const droite = `${F.x + F.c},${F.y} ${F.x + F.c + F.d},${F.y - F.d} ${F.x + F.c + F.d},${F.y + F.c - F.d} ${F.x + F.c},${F.y + F.c}`

const cAvant  = { x: F.x + F.c / 2, y: F.y + F.c / 2 }
const cHaut   = { x: F.x + F.c / 2 + F.d / 2, y: F.y - F.d / 2 }
const cDroite = { x: F.x + F.c + F.d / 2, y: F.y + F.c / 2 - F.d / 2 }

// orange ARTFX assombri : plus la face regarde la lumière, plus elle est claire
const teinte = (k: number) => `rgb(${Math.round(234 * k)},${Math.round(80 * k)},${Math.round(39 * k)})`
const eclaire = computed(() => props.steps >= 2)
const fAvant  = computed(() => teinte(eclaire.value ? 1 : 0.8))
const fHaut   = computed(() => teinte(eclaire.value ? 0.72 : 0.8))
const fDroite = computed(() => teinte(eclaire.value ? 0.42 : 0.8))

// à gauche, à mi-hauteur : « devant » dans cette vue oblique, un peu au-dessus
const SOLEIL = { x: 100, y: 130 }
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Les normales d'un cube et la lumière">
    <defs>
      <marker id="norm-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path d="M0 0 L10 5 L0 10 z" fill="#000" />
      </marker>
    </defs>

    <!-- lumière -->
    <g class="st" :class="{ off: steps < 2 }">
      <line v-for="c in [cAvant, cHaut, cDroite]" :key="c.x"
        :x1="SOLEIL.x" :y1="SOLEIL.y" :x2="c.x" :y2="c.y"
        style="stroke: var(--ndp-gold); stroke-width: 2; stroke-dasharray: 6 4" />
      <circle :cx="SOLEIL.x" :cy="SOLEIL.y" r="22" style="fill: var(--ndp-gold); stroke: #000; stroke-width: 1.5" />
      <text class="cap" :x="SOLEIL.x" :y="SOLEIL.y + 44" text-anchor="middle">lumière</text>
    </g>

    <!-- les faces -->
    <polygon class="line st" :points="avant" :style="{ fill: fAvant }" />
    <polygon class="line st" :points="haut" :style="{ fill: fHaut }" />
    <polygon class="line st" :points="droite" :style="{ fill: fDroite }" />

    <!-- normales -->
    <g class="st" :class="{ off: steps < 1 }">
      <line class="line" :x1="cHaut.x" :y1="cHaut.y" :x2="cHaut.x" :y2="cHaut.y - 70" marker-end="url(#norm-head)" style="stroke-width: 2.5" />
      <line class="line" :x1="cDroite.x" :y1="cDroite.y" :x2="cDroite.x + 80" :y2="cDroite.y" marker-end="url(#norm-head)" style="stroke-width: 2.5" />
      <!-- la normale de la face avant pointe vers nous : ⊙ -->
      <circle :cx="cAvant.x" :cy="cAvant.y" r="11" fill="#fff" stroke="#000" stroke-width="2.5" />
      <circle :cx="cAvant.x" :cy="cAvant.y" r="3.5" fill="#000" />

      <text class="sub" :x="cHaut.x + 14" :y="cHaut.y - 52">normale (0, 1, 0)</text>
      <text class="sub" :x="cDroite.x + 30" :y="cDroite.y + 20">(1, 0, 0)</text>
      <text class="sub" :x="cAvant.x" :y="cAvant.y + 30" text-anchor="middle" style="fill: #fff">(0, 0, 1), vers nous</text>
    </g>

    <text class="cap" x="20" y="290">
      <tspan v-if="steps < 1">Sans lumière : trois faces de la même couleur, le cube paraît plat.</tspan>
      <tspan v-else-if="steps < 2">La normale : perpendiculaire à la face, tournée vers l'extérieur.</tspan>
      <tspan v-else>Plus la normale regarde la lumière, plus la face est claire.</tspan>
    </text>
  </svg>
</template>
