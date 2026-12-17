// Horloge Unity — adapté du tutoriel « Game Objects and Scripts »
// de Jasper Flick, Catlike Coding (code sous licence MIT-0) :
// https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/
//
// Étape U8 — L'heure réelle
// DateTime.Now donne la date et l'heure du système. On convertit les
// heures, minutes et secondes en angles : 360 / 12 = 30 degrés par heure,
// 360 / 60 = 6 degrés par minute ou par seconde.

using System;
using UnityEngine;

public class Clock : MonoBehaviour {

	// const : des constantes, remplacées par leur valeur à la compilation.
	// Le suffixe f écrit un float (sans lui, -30 serait un int).
	const float hoursToDegrees = -30f, minutesToDegrees = -6f, secondsToDegrees = -6f;

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Awake () {
		// On lit l'heure une seule fois : les trois aiguilles sont cohérentes.
		DateTime time = DateTime.Now;
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * time.Hour);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * time.Minute);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * time.Second);
	}
}
