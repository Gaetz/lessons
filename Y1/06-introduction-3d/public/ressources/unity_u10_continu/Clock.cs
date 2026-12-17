// Horloge Unity — adapté du tutoriel « Game Objects and Scripts »
// de Jasper Flick, Catlike Coding (code sous licence MIT-0) :
// https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/
//
// Étape U10 — En continu
// TimeOfDay donne un TimeSpan : le temps écoulé depuis minuit, avec ses
// fractions. TotalHours vaut environ 10.16 à 10 h 09 min 35 s : l'aiguille des
// heures avance entre deux crans, comme sur une vraie horloge.

using System;
using UnityEngine;

public class Clock : MonoBehaviour {

	const float hoursToDegrees = -30f, minutesToDegrees = -6f, secondsToDegrees = -6f;

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Update () {
		TimeSpan time = DateTime.Now.TimeOfDay;
		// Les Total* sont des double ; Unity travaille en float : on convertit.
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * (float)time.TotalHours);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * (float)time.TotalMinutes);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * (float)time.TotalSeconds);
	}
}
