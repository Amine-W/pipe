/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amwahab <amwahab@42.student.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 18:32:09 by amwahab           #+#    #+#             */
/*   Updated: 2025/09/01 11:55:04 by amwahab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_child1(t_pipe *pipex, char **envp)
{
	pipex->pid1 = fork();
	if (pipex->pid1 == 0)
	{
		close(pipex->pipefd[0]);
		close(pipex->outfile);
		if (pipex->infile != -1)
		{
			if (dup2(pipex->infile, STDIN_FILENO) == -1)
				ft_error("dup2 infile");
			close(pipex->infile);
		}
		else
		{
			pipex->devnull = open("/dev/null", O_RDONLY);
			if (dup2(pipex->devnull, STDIN_FILENO) == -1)
				ft_error("dup2 /dev/null");
			close(pipex->devnull);
		}
		if (dup2(pipex->pipefd[1], STDOUT_FILENO) == -1)
			ft_error("dup2 pipefd[1]");
		close(pipex->pipefd[1]);
		if (execve(pipex->path1, pipex->cmd_args1, envp) == -1)
			ft_error("execve error");
	}
}

void	ft_child2(t_pipe *pipex, char **envp)
{
	pipex->pid2 = fork();
	if (pipex->pid2 == 0)
	{
		close(pipex->pipefd[1]);
		close(pipex->infile);
		if (dup2(pipex->pipefd[0], STDIN_FILENO) == -1)
			ft_error("dup2 pipefd[0]");
		close(pipex->pipefd[0]);
		if (pipex->outfile != -1)
		{
			if (dup2(pipex->outfile, STDOUT_FILENO) == -1)
				ft_error("dup2 outfile");
			close(pipex->outfile);
		}
		else
		{
			int devnull = open("/dev/null", O_WRONLY);
			if (dup2(devnull, STDOUT_FILENO) == -1)
				ft_error("dup2 /dev/null");
			close(devnull);
		}
		if (execve(pipex->path2, pipex->cmd_args2, envp) == -1)
			ft_error("execve error");
	}
}

void	ft_wait_children(t_pipe *pipex)
{
	int	status;

	waitpid(pipex->pid1, &status, 0);
	waitpid(pipex->pid2, &status, 0);
	if (pipex->path1)
		free(pipex->path1);
	if (pipex->path2)
		free(pipex->path2);
}