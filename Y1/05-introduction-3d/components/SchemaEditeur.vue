<script setup lang="ts">
/**
 * Bloc 4, étape U1 : les fenêtres de l'éditeur Unity (disposition par défaut).
 * Une fenêtre s'allume à chaque clic, sa légende s'affiche en bas.
 *   steps 0 : la disposition seule
 *   steps 1..6 : Hierarchy, Scene, Game, Inspector, Project, Console
 *
 *   <SchemaEditeur :steps="$clicks" />
 */
const props = withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const FENETRES = [
  { n: 'Hierarchy', x: 10,  y: 40,  w: 150, h: 150, l: 'Hierarchy : les objets de la scène, en arbre parent / enfant.' },
  { n: 'Scene',     x: 170, y: 40,  w: 200, h: 150, l: 'Scene : on construit, on déplace, on tourne les objets.' },
  { n: 'Game',      x: 380, y: 40,  w: 190, h: 150, l: 'Game : ce que voit la caméra, ce que verra le joueur.' },
  { n: 'Inspector', x: 580, y: 40,  w: 170, h: 220, l: 'Inspector : les composants de l\'objet sélectionné, et leurs valeurs.' },
  { n: 'Project',   x: 10,  y: 200, w: 360, h: 60,  l: 'Project : les fichiers du projet (scènes, matériaux, scripts).' },
  { n: 'Console',   x: 380, y: 200, w: 190, h: 60,  l: 'Console : les messages de Debug.Log et les erreurs de compilation.' },
]
const actif = (i: number) => props.steps === i + 1
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Les fenêtres de l'éditeur Unity">
    <!-- barre d'outils et bouton Play -->
    <rect x="10" y="8" width="740" height="24" rx="3" style="fill: #f0f0f0; stroke: var(--ndp-grey); stroke-width: 1" />
    <polygon points="372,13 372,27 384,20" style="fill: var(--ndp-ink)" />
    <text class="sub" x="392" y="24">Play</text>

    <g v-for="(f, i) in FENETRES" :key="f.n">
      <rect :x="f.x" :y="f.y" :width="f.w" :height="f.h" rx="3"
        class="st"
        :style="actif(i)
          ? 'fill: var(--ndp-orange); fill-opacity: .14; stroke: var(--ndp-orange); stroke-width: 2.5'
          : 'fill: #fff; stroke: var(--ndp-ink); stroke-width: 1.2'" />
      <rect :x="f.x" :y="f.y" :width="f.w" height="20" rx="3" style="fill: #e8e8e8" />
      <text class="t" :x="f.x + 8" :y="f.y + 15" style="font-size: 12px">{{ f.n }}</text>
    </g>

    <text class="cap" x="380" y="290" text-anchor="middle">
      {{ steps >= 1 && steps <= FENETRES.length ? FENETRES[steps - 1].l : 'La disposition par défaut : six fenêtres, toutes déplaçables.' }}
    </text>
  </svg>
</template>
