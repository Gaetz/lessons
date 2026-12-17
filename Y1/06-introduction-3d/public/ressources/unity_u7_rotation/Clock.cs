// Horloge Unity — adapté du tutoriel « Game Objects and Scripts »
// de Jasper Flick, Catlike Coding (code sous licence MIT-0) :
// https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/
//
// Étape U7 — Tourner par le code
// Awake est appelée une fois, quand le composant se réveille (au lancement
// du mode Play). On tourne le pivot des heures de -30 degrés autour de Z :
// l'aiguille montre une heure.

using UnityEngine;

public class Clock : MonoBehaviour {

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Awake () {
		// localRotation : la rotation par rapport au parent (celle de l'Inspector).
		// Unity tourne dans le sens inverse des aiguilles : -30 = sens horaire.
		hoursPivot.localRotation = Quaternion.Euler(0, 0, -30);
	}
}
