<script setup lang="ts">
/**
 * Étape 0C : déplacer la caméra à droite = déplacer le monde à gauche.
 * Vu de dessus, la caméra regarde vers −Z (vers le haut du schéma).
 *   steps ≥ 1 : la caméra bouge, le cube reste
 *   steps ≥ 2 : la caméra reste, le cube bouge — même position relative
 *
 *   <SchemaCamera :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const C = 17    // demi-côté du cube
const DX = 100  // déplacement montré

// A : la caméra va de 120 à 220, le cube reste en 195
const A = { cam0: 120, cam: 220, cube: 195 }
// B : la caméra reste en 560, le cube va de 635 à 535 (même écart final : 25)
const B = { cam: 560, cube0: 635, cube: 535 }

const YC = 205  // ligne des caméras
const YO = 105  // ligne des cubes, dans le champ de vision

// un appareil : corps + champ de vision tourné vers le haut
const cone = (x: number) => `M${x} ${YC - 8} L${x - 60} ${YC - 120} L${x + 60} ${YC - 120} Z`
</script>

<template>
  <svg class="sch" viewBox="0 0 760 290" role="img" aria-label="Déplacer la caméra ou déplacer le monde donne la même image">
    <defs>
      <marker id="cam-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path class="head" d="M0 0 L10 5 L0 10 z" />
      </marker>
    </defs>

    <!-- A -->
    <g class="st" :class="{ off: steps < 1 }">
      <text class="t" x="170" y="24" text-anchor="middle">la caméra va à droite</text>

      <rect class="ghost" :x="A.cam0 - 14" :y="YC - 8" width="28" height="20" />
      <path :d="cone(A.cam)" style="fill: var(--ndp-blue); opacity: .12" />
      <rect class="line" :x="A.cam - 14" :y="YC - 8" width="28" height="20" style="fill: var(--ndp-blue)" />
      <path class="arr" :d="`M${A.cam0 + 18} ${YC + 32} H${A.cam - 4}`" marker-end="url(#cam-head)" />

      <rect class="line" :x="A.cube - C" :y="YO - C" :width="2 * C" :height="2 * C" style="fill: var(--ndp-sand)" />
    </g>

    <!-- égalité -->
    <text class="st" :class="{ off: steps < 2 }" x="380" y="160" text-anchor="middle"
      style="font-size: 40px; font-weight: 900; fill: var(--ndp-orange)">=</text>

    <!-- B -->
    <g class="st" :class="{ off: steps < 2 }">
      <text class="t" x="580" y="24" text-anchor="middle">le monde va à gauche</text>

      <path :d="cone(B.cam)" style="fill: var(--ndp-blue); opacity: .12" />
      <rect class="line" :x="B.cam - 14" :y="YC - 8" width="28" height="20" style="fill: var(--ndp-blue)" />
      <text class="sub" :x="B.cam" :y="YC + 28" text-anchor="middle">la caméra reste à l'origine</text>

      <rect class="ghost" :x="B.cube0 - C" :y="YO - C" :width="2 * C" :height="2 * C" />
      <rect class="line" :x="B.cube - C" :y="YO - C" :width="2 * C" :height="2 * C" style="fill: var(--ndp-sand)" />
      <path class="arr" :d="`M${B.cube0 - 4} ${YO - 32} H${B.cube + 4}`" marker-end="url(#cam-head)" />
    </g>

    <text class="cap st" :class="{ off: steps < 2 }" x="380" y="280" text-anchor="middle">même position relative : même image à l'écran</text>
  </svg>
</template>
