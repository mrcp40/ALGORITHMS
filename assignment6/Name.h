#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <ctime>

namespace Name
{
	

	const std::vector<std::string> FIRST_NAMES = {
		"James", "Mary", "John", "Patricia", "Robert", "Jennifer",
		"Michael", "Linda", "William", "Elizabeth", "David", "Barbara",
		"Richard", "Susan", "Joseph", "Jessica", "Thomas", "Sarah",
		"Charles", "Karen", "Christopher", "Nancy", "Daniel", "Lisa",
		"Matthew", "Betty", "Anthony", "Helen", "Mark", "Sandra",
		"Donald", "Donna", "Steven", "Carol", "Paul", "Ruth",
		"Andrew", "Sharon", "Joshua", "Michelle", "Kenneth", "Laura",
		"Kevin", "Sarah", "Brian", "Kimberly", "George", "Deborah",
		"Timothy", "Amy", "Ronald", "Angela", "Edward", "Melissa",
		"Jason", "Brenda", "Jeffrey", "Anna", "Ryan", "Rebecca",
		"Jacob", "Virginia", "Gary", "Kathleen", "Nicholas", "Pamela",
		"Eric", "Martha", "Jonathan", "Debra", "Stephen", "Amanda",
		"Larry", "Stephanie", "Justin", "Carolyn", "Scott", "Christine",
		"Brandon", "Marie", "Benjamin", "Janet", "Samuel", "Catherine",
		"Raymond", "Frances", "Gregory", "Ann", "Frank", "Joyce",
		"Alexander", "Diane", "Patrick", "Alice", "Jack", "Julie"
	};

	const std::vector<std::string> LAST_NAMES = {
		"Smith", "Johnson", "Williams", "Brown", "Jones", "Garcia",
		"Miller", "Davis", "Rodriguez", "Martinez", "Hernandez", "Lopez",
		"Gonzalez", "Wilson", "Anderson", "Thomas", "Taylor", "Moore",
		"Jackson", "Martin", "Lee", "Perez", "Thompson", "White",
		"Harris", "Sanchez", "Clark", "Ramirez", "Lewis", "Robinson",
		"Walker", "Young", "Allen", "King", "Wright", "Scott",
		"Torres", "Nguyen", "Hill", "Flores", "Green", "Adams",
		"Nelson", "Baker", "Hall", "Rivera", "Campbell", "Mitchell",
		"Carter", "Roberts", "Turner", "Phillips", "Evans", "Collins",
		"Edwards", "Stewart", "Morris", "Murphy", "Cook", "Rogers",
		"Morgan", "Peterson", "Cooper", "Reed", "Bailey", "Bell",
		"Howard", "Ward", "Cox", "Diaz", "Richardson", "Wood",
		"Watson", "Brooks", "Bennett", "Gray", "James", "Reyes",
		"Cruz", "Hughes", "Price", "Myers", "Long", "Foster",
		"Sanders", "Ross", "Powell", "Sullivan", "Russell", "Ortiz",
		"Jenkins", "Perry", "Butler", "Barnes", "Fisher", "Henderson"
	};


	template<typename T>
	inline const T& random_choice(const std::vector<T>& vec)
	{
		
		return vec[rand()%vec.size()];
	}

	inline std::string GenerateRandomFullName()
	{
		return random_choice(FIRST_NAMES) + " " + random_choice(LAST_NAMES);
	}

	inline std::string GenerateRandomFirstName()
	{
		return random_choice(FIRST_NAMES);
	}
	inline std::string GenerateRandomLastName()
	{
		return random_choice(LAST_NAMES);
	}
}

