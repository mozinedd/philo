/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 17:22:52 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/06 20:30:06 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void print_philo(t_philo *philo)
{
    // It’s best to lock print mutex to avoid interleaved output in multithreaded env
    printf("Philosopher [ID: %d]:\n", philo->id_philo);
    printf("  time_last_mul: %ld\n", philo->time_last_mul);
    printf("  mules_eaten: %d\n", philo->mules_eaten);
}
void print_philo_config(t_philo_config *config)
{
	pthread_mutex_lock(&config->print_mtx);
    printf("Philo Config:\n");
    printf("  num_philo: %ld\n", config->num_philo);
    printf("  time_to_die: %ld\n", config->time_to_die);
    printf("  time_to_eat: %ld\n", config->time_to_eat);
    printf("  time_to_sleep: %ld\n", config->time_to_sleep);
    printf("  num_of_mult: %ld\n", config->num_of_mult);
    printf("  start_time: %ld\n", config->start_time);
    printf("  simulation_running: %d\n", config->sumulation_running);
	
    printf("==============[Philos]=================\n");
	for (int i = 0; i < config->num_philo; i++)
	{
		print_philo(&config->philosophers[i]);
	}
    printf("===============================\n\n\n\n");
	pthread_mutex_unlock(&config->print_mtx);
}





int main(int ac, char **av)
{
	t_philo_config *philo_config;
	pthread_t 		th_monitory;
	t_philo *philo;

	if (ac != 6 && ac != 5)
		return (printf("Invalid number of arguments\n"), -1);
	if (!check_arg_parse(ac, av))
		return (printf("Invalid argument\n"), -1);
	philo_config = malloc(sizeof(t_philo_config));
	if (!philo_config)
		return (-1);
	memset(philo_config, 0, sizeof(t_philo_config)); // security | avod undifining behavior
	philo_config->num_philo = ft_atoi(av[1]);
	philo_config->time_to_die =  ft_atoi(av[2]);
	philo_config->time_to_eat =  ft_atoi(av[3]);
	philo_config->time_to_sleep =  ft_atoi(av[4]);
	if (ac == 6)
		philo_config->num_of_mult =  ft_atoi(av[5]);
	else
		philo_config->num_of_mult = -1;
	philo_config->sumulation_running = 1;
	// philo_config->start_time = current_time();
	philo_config->forks = malloc(sizeof(pthread_mutex_t) * philo_config->num_philo);
	if (!philo_config->forks)
	{
		free(philo_config);
		return (-1);
	}
	memset(philo_config->forks, 0, sizeof(pthread_mutex_t) * philo_config->num_philo);
	if (pthread_mutex_init(&philo_config->die_mtx, NULL) != 0)
	{
		// free  config
		//return (-1);
		free(philo_config);
		return (-1);
	}
	if (pthread_mutex_init(&philo_config->print_mtx, NULL) != 0)
	{
		// free config
		// destroy die mutx
		// return -1;
		pthread_mutex_destroy(&philo_config->die_mtx);
		free(philo_config);
		return (-1);
	}
	int i = 0;
	while (i < philo_config->num_philo)
	{
		if (pthread_mutex_init(&philo_config->forks[i], NULL) != 0)
		{
			// free config
			// destroy die mutex 
			// destroy print mutex
			// return -1; 
			pthread_mutex_destroy(&philo_config->die_mtx);
			pthread_mutex_destroy(&philo_config->print_mtx);
			int k = 0 ; 
			while (k < i)
			{
				pthread_mutex_destroy(&philo_config->forks[k]);
				k++;
			}
			free(philo_config);
			return (-1);
		}
		i++;
	}
	// init philo
	philo_config->philosophers = malloc(sizeof (t_philo) * philo_config->num_philo);
	if (!philo_config->philosophers)
	{
		// free config
		// destory all mutex : die mutex : print mutex : forks mutexes ++++++> all of them
		return (-1);
	}
	memset(philo_config->philosophers, 0, sizeof(t_philo)  * philo_config->num_philo);
	int j = 0 ; 
	philo = NULL;
	while (j < philo_config->num_philo)
	{
		philo = philo_config->philosophers + j;
		philo->philo_config = philo_config;
		philo->id_philo = j + 1;
		philo->time_last_mul = current_time();
		philo->right_fork = philo_config->forks + j;
		philo->left_fork = philo_config->forks + ((j + 1) % philo_config->num_philo);
		philo_config->start_time = current_time();
		if (pthread_create(&philo->thread, NULL, philo_routine, philo) != 0)
		{
			printf("am over here : thread faieler\n");
			// free config all of them
			// destroy all mutex : die mutex : print mutex : forks mutexes
			// join all theads until the failler one
			// return -1;00
			free(philo_config);
			pthread_mutex_destroy(&philo_config->die_mtx);
			pthread_mutex_destroy(&philo_config->print_mtx);
			int k = 0 ; 
			while (k < philo_config->num_of_mult)
			{
				pthread_mutex_destroy(philo_config->forks + k);
				k++;
			}
			int a = 0; 
			while (a < j)
			{
				philo = philo_config->philosophers + a;
				pthread_join(philo->thread, NULL);
				a++;
			}
			return (-1);
		}
		j++;
	}




	// print_philo_config(philo_config);





	if (pthread_create(&th_monitory, NULL, monitor, philo_config) != 0)
	{
		// free config all of them
		// destroy all mutex : die mutex : print mutex : forks mutexes
		// join all philo threads
		// return -1;
		pthread_mutex_destroy(&philo_config->die_mtx);
		pthread_mutex_destroy(&philo_config->print_mtx);
		int k = 0 ; 
		while (k < philo_config->num_of_mult)
		{
			pthread_mutex_destroy(philo_config->forks + k);
			k++;
		}
		int a = 0; 
		while (a < philo_config->num_philo)
		{
			t_philo *philo = philo_config->philosophers + a;
			pthread_join(philo->thread, NULL);
			a++;
		}
		free(philo_config);
		return (-1);
	}

	int d = 0; 
	while (d < philo_config->num_philo)
	{
		t_philo *philo = philo_config->philosophers + d;
		pthread_join(philo->thread, NULL);
		d++;
	}
	pthread_join(th_monitory, NULL);
	
	/// if every thing good : free everything and destroy all mutex and joing all philo threds and then return 1;
	/// needed over here
	return (1);
}
