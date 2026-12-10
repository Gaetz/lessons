<script setup lang="ts">
/**
 * Pong, étape 1 : la pile se vide seule, le tas non.
 *   steps ≥ 1 : pendant le jeu
 *   steps ≥ 2 : fin de main() sans SDL_DestroyWindow, la fenêtre est perdue
 *   steps ≥ 3 : fin de main() avec SDL_DestroyWindow, tout est rendu
 * Version fixe pour le document : public/ressources/cours/img/pong-pile-tas.svg
 *
 *   <SchemaPileTas :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const cas = [
  { t: 'Pendant le jeu',        pile: true,  tas: true,  l1: 'la carte est dans la pile,', l2: 'la fenêtre dans le tas' },
  { t: 'Fin, sans nettoyer',    pile: false, tas: true,  l1: 'la carte a disparu,',        l2: 'la fenêtre est perdue' },
  { t: 'Fin, après nettoyage',  pile: false, tas: false, l1: 'on a rendu la fenêtre',      l2: 'avant de perdre la carte' },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 280" role="img" aria-label="La pile se vide seule à la fin de main ; la fenêtre reste dans le tas si on ne la détruit pas">
    <defs>
      <marker id="pt-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>
    <g v-for="(c, i) in cas" :key="c.t" class="st" :class="{ off: steps < i + 1 }" :transform="`translate(${i * 260}, 0)`">
      <text class="t" x="120" y="18" text-anchor="middle">{{ c.t }}</text>
      <rect x="0" y="50" width="105" height="165" style="fill: #f6f6f2" />
      <rect x="135" y="50" width="105" height="165" style="fill: #eef3f8" />
      <text class="cap" x="52" y="43" text-anchor="middle">la pile</text>
      <text class="cap" x="187" y="43" text-anchor="middle" style="fill: var(--ndp-blue)">le tas</text>

      <template v-if="c.pile">
        <rect class="box" x="10" y="75" width="85" height="36" rx="4" style="stroke: var(--ndp-orange)" />
        <text class="mono" x="52" y="98" text-anchor="middle">window</text>
        <rect class="box" x="10" y="130" width="85" height="36" />
        <text class="mono" x="52" y="153" text-anchor="middle">gameover</text>
        <path class="arr" d="M95 93 L144 93" marker-end="url(#pt-head)" />
      </template>
      <text v-else class="sub" x="52" y="136" text-anchor="middle">vidée</text>

      <template v-if="c.tas">
        <rect class="box" x="147" y="70" width="81" height="56" :style="c.pile ? '' : 'stroke: #D62828; stroke-width: 2.5'" />
        <rect x="147" y="70" width="81" height="12" style="fill: var(--ndp-ink)" />
        <text class="sub" x="187" y="108" text-anchor="middle">la fenêtre</text>
      </template>
      <text v-else class="sub" x="187" y="136" text-anchor="middle">rendu</text>

      <text class="cap" x="120" y="243" text-anchor="middle" :style="i === 1 ? 'fill: #D62828; font-weight: 800' : ''">{{ c.l1 }}</text>
      <text class="cap" x="120" y="262" text-anchor="middle" :style="i === 1 ? 'fill: #D62828; font-weight: 800' : ''">{{ c.l2 }}</text>
    </g>
  </svg>
</template>
