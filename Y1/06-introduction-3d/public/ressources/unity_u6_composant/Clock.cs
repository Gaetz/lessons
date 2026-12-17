// Horloge Unity — adapté du tutoriel « Game Objects and Scripts »
// de Jasper Flick, Catlike Coding (code sous licence MIT-0) :
// https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/
//
// Étape U6 — Un script, un composant
// La classe Clock devient un composant (MonoBehaviour) qu'on ajoute à
// l'objet Clock. Ses trois champs sont reliés aux pivots dans l'Inspector.

using UnityEngine;

public class Clock : MonoBehaviour {

	// Privé, mais visible et sauvegardé dans l'Inspector grâce à l'attribut.
	// On y glisse les objets Hours/Minutes/Seconds Arm Pivot de la scène.
	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;
}
