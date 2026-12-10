<script setup lang="ts">
/**
 * La boucle de jeu. Un clic par boîte, puis le retour de la boucle.
 *   fonctions : affiche le nom des fonctions de l'étape 7 sous chaque temps
 *
 *   <SchemaBoucle :steps="$clicks" fonctions />
 */
withDefaults(defineProps<{ steps?: number; fonctions?: boolean }>(), { steps: 99, fonctions: false })

const temps = [
  { x: 10,  l: 'Préparer',       s: 'ouvrir la fenêtre',   f: 'setup()' },
  { x: 180, l: 'Lire',           s: 'les actions du joueur', f: 'handleInputs()' },
  { x: 320, l: 'Mettre à jour',  s: 'les nombres',         f: 'update()' },
  { x: 460, l: 'Dessiner',       s: 'une image',           f: 'draw()' },
  { x: 630, l: 'Nettoyer',       s: 'tout rendre à SDL',   f: 'cleanup()' },
]
const boucle = (i: number) => i >= 1 && i <= 3
</script>

<template>
  <svg class="sch" viewBox="0 0 760 210" role="img" aria-label="Préparer, puis répéter lire, mettre à jour, dessiner, et enfin nettoyer">
    <defs>
      <marker id="bo-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>

    <g v-for="(t, i) in temps" :key="t.l" class="st" :class="{ off: steps < i + 1 }">
      <rect class="box" :x="t.x" y="80" width="120" height="62" rx="3"
        :style="boucle(i) ? 'stroke: var(--ndp-orange); stroke-width: 2.5' : ''" />
      <text class="cap" :x="t.x + 60" y="107" text-anchor="middle" style="font-weight: 800">{{ t.l }}</text>
      <text class="sub" :x="t.x + 60" y="126" text-anchor="middle">{{ t.s }}</text>
      <text v-if="fonctions" class="mono" :x="t.x + 60" y="162" text-anchor="middle" style="font-size: 13px">{{ t.f }}</text>
      <path v-if="i > 0" class="arr" :d="`M${temps[i - 1].x + 122} 111 L${t.x - 3} 111`" marker-end="url(#bo-head)" />
    </g>

    <g class="st" :class="{ off: steps < 6 }">
      <path class="arr" d="M520 78 C520 20, 240 20, 240 76" marker-end="url(#bo-head)" />
      <text class="lab" x="380" y="24" text-anchor="middle">tant que la partie n'est pas finie</text>
    </g>
  </svg>
</template>
