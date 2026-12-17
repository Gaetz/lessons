// Horloge Unity — adapté du tutoriel « Game Objects and Scripts »
// de Jasper Flick, Catlike Coding (code sous licence MIT-0) :
// https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/
//
// Étape U9 — Animer
// Seul changement : Awake devient Update. Unity appelle Update à chaque
// frame, comme le update() d'openFrameworks : l'horloge suit l'heure.

using System;
using UnityEngine;

public class Clock : MonoBehaviour {

	const float hoursToDegrees = -30f, minutesToDegrees = -6f, secondsToDegrees = -6f;

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Update () {
		DateTime time = DateTime.Now;
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * time.Hour);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * time.Minute);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * time.Second);
	}
}
