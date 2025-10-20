#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
    int start_time;
    int is_completed;
};

int compare_by_arrival(const void *a, const void *b) {
    const struct Process *proc_a = a;
    const struct Process *proc_b = b;
    if (proc_a->arrival_time != proc_b->arrival_time)
        return proc_a->arrival_time - proc_b->arrival_time;
    return proc_a->process_id - proc_b->process_id;
}

void print_gantt_chart(int *gantt_order, int process_count) {
    printf("The Gantt Chart -> ");
    for (int i = 0; i < process_count; ++i) {
        printf("| P%d ", gantt_order[i]);
    }
    printf("|\n");
}

void print_process_table(struct Process *process_list, int total_processes, int *execution_order, int order_count) {
    printf("PID\tAT\tBT\tWT\tTAT\tRT\n");
    for (int i = 0; i < order_count; ++i) {
        int current_pid = execution_order[i];
        for (int j = 0; j < total_processes; ++j) {
            if (process_list[j].process_id == current_pid) {
                printf("%d\t%d\t%d\t%d\t%d\t%d\n",
                       process_list[j].process_id,
                       process_list[j].arrival_time,
                       process_list[j].burst_time,
                       process_list[j].waiting_time,
                       process_list[j].turnaround_time,
                       process_list[j].response_time);
                break;
            }
        }
    }
}

void display_averages(struct Process *process_list, int total_processes) {
    double total_waiting_time = 0.0;
    double total_turnaround_time = 0.0;
    double total_response_time = 0.0;

    for (int i = 0; i < total_processes; ++i) {
        total_waiting_time += process_list[i].waiting_time;
        total_turnaround_time += process_list[i].turnaround_time;
        total_response_time += process_list[i].response_time;
    }

    printf("\nThe Average Waiting Time -> %.2f\n", total_waiting_time / total_processes);
    printf("The Average Turnaround Time -> %.2f\n", total_turnaround_time / total_processes);
    printf("Average Response Time -> %.2f\n", total_response_time / total_processes);
}

void simulate_fcfs(struct Process *input_processes, int total_processes) {
    struct Process *process_list = malloc(total_processes * sizeof(struct Process));
    for (int i = 0; i < total_processes; ++i)
        process_list[i] = input_processes[i];

    qsort(process_list, total_processes, sizeof(struct Process), compare_by_arrival);

    int current_time = 0;
    int *gantt_order = malloc(total_processes * sizeof(int));

    for (int i = 0; i < total_processes; ++i) {
        if (current_time < process_list[i].arrival_time)
            current_time = process_list[i].arrival_time;

        process_list[i].start_time = current_time;
        process_list[i].waiting_time = process_list[i].start_time - process_list[i].arrival_time;
        process_list[i].response_time = process_list[i].waiting_time;
        process_list[i].turnaround_time = process_list[i].waiting_time + process_list[i].burst_time;
        current_time += process_list[i].burst_time;

        gantt_order[i] = process_list[i].process_id;
    }

    printf("========| First Come First Served (FCFS) |========\n");
    print_gantt_chart(gantt_order, total_processes);
    print_process_table(process_list, total_processes, gantt_order, total_processes);
    display_averages(process_list, total_processes);

    free(process_list);
    free(gantt_order);
}

void simulate_sjf(struct Process *input_processes, int total_processes) {
    struct Process *process_list = malloc(total_processes * sizeof(struct Process));
    for (int i = 0; i < total_processes; ++i) {
        process_list[i] = input_processes[i];
        process_list[i].is_completed = 0;
        process_list[i].start_time = -1;
    }

    qsort(process_list, total_processes, sizeof(struct Process), compare_by_arrival);

    int completed_count = 0;
    int current_time = 0;
    int *gantt_order = malloc(total_processes * sizeof(int));
    int gantt_index = 0;

    while (completed_count < total_processes) {
        int selected_index = -1;
        int shortest_burst = INT_MAX;

        for (int i = 0; i < total_processes; ++i) {
            if (!process_list[i].is_completed && process_list[i].arrival_time <= current_time) {
                if (process_list[i].burst_time < shortest_burst ||
                    (process_list[i].burst_time == shortest_burst && process_list[i].arrival_time < process_list[selected_index].arrival_time) ||
                    (process_list[i].burst_time == shortest_burst && process_list[i].arrival_time == process_list[selected_index].arrival_time &&
                     process_list[i].process_id < process_list[selected_index].process_id)) {
                    shortest_burst = process_list[i].burst_time;
                    selected_index = i;
                }
            }
        }

        if (selected_index == -1) {
            int next_arrival = INT_MAX;
            for (int i = 0; i < total_processes; ++i)
                if (!process_list[i].is_completed && process_list[i].arrival_time < next_arrival)
                    next_arrival = process_list[i].arrival_time;
            current_time = next_arrival;
            continue;
        }

        process_list[selected_index].start_time = current_time;
        process_list[selected_index].waiting_time = process_list[selected_index].start_time - process_list[selected_index].arrival_time;
        process_list[selected_index].response_time = process_list[selected_index].waiting_time;
        process_list[selected_index].turnaround_time = process_list[selected_index].waiting_time + process_list[selected_index].burst_time;

        current_time += process_list[selected_index].burst_time;
        process_list[selected_index].is_completed = 1;
        gantt_order[gantt_index++] = process_list[selected_index].process_id;
        completed_count++;
    }

    printf("========| Shortest Job First (SJF) |========\n");
    print_gantt_chart(gantt_order, gantt_index);
    print_process_table(process_list, total_processes, gantt_order, gantt_index);
    display_averages(process_list, total_processes);

    free(process_list);
    free(gantt_order);
}

int main() {
    int process_count;
    printf("Please input the number of processes -> ");
    if (scanf("%d", &process_count) != 1 || process_count <= 0) {
        fprintf(stderr, "Invalid number of processes\n");
        return 1;
    }

    struct Process *process_list = malloc(process_count * sizeof(struct Process));

    for (int i = 0; i < process_count; ++i) {
        process_list[i].process_id = i + 1;
        printf("Please input the arrival time (1-st number) and burst time (2-nd number) for each process (Use the 'Space' button between them), Process #%d -> ", i + 1);

        if (scanf("%d %d", &process_list[i].arrival_time, &process_list[i].burst_time) != 2) {
            fprintf(stderr, "Invalid input\n");
            free(process_list);
            return 1;
        }

        process_list[i].turnaround_time = 0;
        process_list[i].waiting_time = 0;
        process_list[i].response_time = 0;
        process_list[i].start_time = -1;
        process_list[i].is_completed = 0;
    }

    printf("\n");
    simulate_fcfs(process_list, process_count);
    printf("\n");
    simulate_sjf(process_list, process_count);

    free(process_list);
    return 0;
}


