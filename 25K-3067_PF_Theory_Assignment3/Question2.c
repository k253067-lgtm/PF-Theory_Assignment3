#include <stdio.h>
#define CONSUMPTION_PER_PLANET 1000

int calculateFuel(int fuel, int recharge, int solarBonus, int planet, int totalPlanets);

int main()
{
	int fuel, recharge, solarbonus, planet, totalplanets;
	printf("Enter starting fuel, recharge amount in gravitational field, bonus fuel after every fourth planet , planet number to start from, and total number of planets:\n");
	scanf("%d %d %d %d %d", &fuel, &recharge, &solarbonus, &planet, &totalplanets);
	calculateFuel(fuel, recharge, solarbonus, planet, totalplanets);
	return 0;
}

int calculateFuel(int fuel, int recharge, int solarBonus, int planet, int totalPlanets)
{
	int gravassist= 0;

	if (planet > totalPlanets) {
		printf("All planets visited\n");
		return fuel;
	}
	else if (fuel <= 0) {
		printf("Fuel Depleted. Last planet:  . %d\n", planet - 1);
		return fuel;
	}
	else {
		
		printf("Gravitational assist for this planet?[1=Yes/0=No]: ");
		scanf("%d", &gravassist);

		if (planet%4!= 0) {
			if (gravassist == 1) {
				printf("Planet %d: Fuel= %d\n", planet, fuel);
				return calculateFuel(fuel - CONSUMPTION_PER_PLANET +recharge, recharge, solarBonus, planet +1, totalPlanets);
			}
			else {
				printf("Planet %d: Fuel= %d\n", planet, fuel);
				return calculateFuel(fuel - CONSUMPTION_PER_PLANET, recharge, solarBonus, planet+ 1, totalPlanets);
			}

		}
		else {
			if (gravassist ==1) {
				printf("Planet %d: Fuel= %d\n", planet, fuel);
				return calculateFuel(fuel - CONSUMPTION_PER_PLANET+recharge+solarBonus, recharge, solarBonus, planet +1, totalPlanets);
			}
			else {
				printf("Planet %d: Fuel= %d\n", planet, fuel);
				return calculateFuel(fuel - CONSUMPTION_PER_PLANET +solarBonus, recharge, solarBonus, planet + 1, totalPlanets);
			}
		}
	}
}
