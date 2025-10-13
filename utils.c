/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 01:21:23 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/10 02:36:26 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <signal.h>
#include <libft.h>

static const char *const	g_sys_siglist[] = {
[SIGHUP] = "Hangup",
[SIGINT] = "Interrupt",
[SIGQUIT] = "Quit",
[SIGILL] = "Illegal instruction",
[SIGTRAP] = "Trace/breakpoint trap",
[SIGABRT] = "Abort",
	#if defined(SIGIOT) && !defined(SIGABRT)
[SIGIOT] = "IOT trap",
	#endif
[SIGBUS] = "Bus error",
[SIGFPE] = "Floating point exception",
[SIGKILL] = "Kill",
[SIGUSR1] = "User-defined signal 1",
[SIGSEGV] = "Segmentation fault",
[SIGUSR2] = "User-defined signal 2",
[SIGPIPE] = "Broken pipe",
[SIGALRM] = "Alarm clock",
[SIGTERM] = "Termination",
	#if defined(SIGSTKFLT)
[SIGSTKFLT] = "Stack fault",
	#endif
[SIGCHLD] = "Child exited",
[SIGCONT] = "Continue",
[SIGSTOP] = "Stop (cannot be caught or ignored)",
[SIGTSTP] = "Stop typed at terminal",
[SIGTTIN] = "Terminal input for background process",
[SIGTTOU] = "Terminal output for background process",
[SIGURG] = "Urgent condition on socket",
[SIGXCPU] = "CPU time limit exceeded",
[SIGXFSZ] = "File size limit exceeded",
[SIGVTALRM] = "Virtual alarm clock",
[SIGPROF] = "Profiling timer expired",
[SIGWINCH] = "Window size change",
	#if defined(SIGPOLL)
[SIGPOLL] = "Pollable event (Sys V)",
	#endif
	#if defined(SIGPWR)
[SIGPWR] = "Power failure",
	#endif
[SIGSYS] = "Bad system call"
};

static const size_t			g_sys_siglist_size
	= sizeof(g_sys_siglist) / sizeof(g_sys_siglist[0]);

const char	*ft_strsignal(int n)
{
	const char	*tmp;

	if (0 <= n && (size_t)n <= g_sys_siglist_size)
		tmp = g_sys_siglist[n];
	else
		tmp = NULL;
	if (tmp)
		return (tmp);
	return ("Unknown signal");
}

const char	*ft_getenv(const char *name, char *const *envp)
{
	char *const	*tmp;
	size_t		len;

	len = ft_strlen(name);
	tmp = envp;
	while (*tmp && (ft_strncmp(*tmp, name, len) || (*tmp)[len] != '='))
		tmp++;
	if (!*tmp)
		return (NULL);
	return (&(*tmp)[len + 1]);
}
