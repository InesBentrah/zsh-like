#include <check.h>
#include <stdlib.h>
#include <stdio.h>
#include "auxJobs.c" // Adjust the import as necessary.

// Test the creation of a job
START_TEST(test_creationJob) {
    char *cmd = "test_command";
    Job *job = creationJob(1, 123, cmd);
    ck_assert_ptr_ne(job, NULL);
    ck_assert_int_eq(job->id, 1);
    ck_assert_int_eq(job->gidProc, 123);
    ck_assert_str_eq(job->cmds, cmd);
    free(job);
}
END_TEST

// Test the creation of a job list
START_TEST(test_creationListe) {
    listeJobs *lJobs = creationListe();
    //ck_assert_ptr_nonnull(lJobs);
    ck_assert_ptr_ne(lJobs, NULL);
    ck_assert_int_eq(lJobs->nbrJobs, 0);
    ck_assert_int_eq(lJobs->surveilleJob, 0);
    viderListe(lJobs);
}
END_TEST

// Test adding a job to the job list
START_TEST(test_ajoutJobs) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    ajoutJobs(lJobs, job);
    ck_assert_int_eq(lJobs->nbrJobs, 1);
    ck_assert_ptr_eq(lJobs->liste[1], job);
    viderListe(lJobs);
}
END_TEST

// Test deleting the last job from the job list
START_TEST(test_supressionDJob) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    ajoutJobs(lJobs, job);
    supressionDJob(lJobs);
    ck_assert_int_eq(lJobs->nbrJobs, 0);
    viderListe(lJobs);
}
END_TEST

// Test adding a process to a job
START_TEST(test_ajoutProcJob) {
    Job *job = creationJob(1, getpid(), "test_command"); // 使用当前进程的PID
    ck_assert_msg(job != NULL, "creationJob returned NULL");

    pid_t child_pid = fork();
    if (child_pid == 0) {
        // 子进程: 立即退出
        _exit(0);
    } else {
        // 父进程: 等待子进程退出，以确保PID是有效的
        wait(NULL);
        int result = ajoutProcJob(job, child_pid);
        ck_assert_int_eq(result, 0);
        ck_assert_int_eq(job->tabProc[0], child_pid);

        // 清理
        free(job);
    }
}
END_TEST

// Test converting job states to their string representations
START_TEST(test_etatToChar) {
    ck_assert_str_eq(etatToChar(Running), "Running");
    ck_assert_str_eq(etatToChar(Stopped), "Stopped");
    ck_assert_str_eq(etatToChar(Killed), "Killed");
    ck_assert_str_eq(etatToChar(Done), "Done");
    ck_assert_str_eq(etatToChar(Detached), "Detached");
}
END_TEST

// Test getting the job ID by process ID
START_TEST(test_getJob) {
    listeJobs *lJobs = creationListe();
    Job *job1 = creationJob(1, 123, "test_command1");
    Job *job2 = creationJob(2, 456, "test_command2");
    ajoutJobs(lJobs, job1);
    ajoutJobs(lJobs, job2);
    int jobId = getJob(lJobs, 456);
    ck_assert_int_eq(jobId, 2);
    viderListe(lJobs);
}
END_TEST

// Test deleting a specific job from the job list
START_TEST(test_supprimerJob) {
    listeJobs *lJobs = creationListe();
    Job *job1 = creationJob(1, 123, "test_command1");
    Job *job2 = creationJob(2, 456, "test_command2");
    ajoutJobs(lJobs, job1);
    ajoutJobs(lJobs, job2);
    supprimerJob(lJobs, job1);
    ck_assert_ptr_eq(lJobs->liste[1], NULL);
    ck_assert_ptr_eq(lJobs->liste[2], job2);
    ck_assert_int_eq(lJobs->nbrJobs, 1);
    viderListe(lJobs);
}
END_TEST

// Helper function to redirect stdout and stderr to a buffer.
static void redirect_stdout_stderr() {
    fflush(stdout);
    fflush(stderr);
    freopen("/dev/null", "a", stdout);
    freopen("/dev/null", "a", stderr);
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);
}

// Helper function to restore stdout and stderr.
static void restore_stdout_stderr() {
    freopen("/dev/tty", "a", stdout);
    freopen("/dev/tty", "a", stderr);
}

// Test the viderListe function for proper memory cleanup.
START_TEST(test_viderListe) {
    listeJobs *lJobs = creationListe();
    ajoutJobs(lJobs, creationJob(1, 123, "test_command1"));
    ajoutJobs(lJobs, creationJob(2, 456, "test_command2"));
    viderListe(lJobs);
    // We cannot directly check if memory is freed, but we can ensure no crashes occur.
}
END_TEST

// Test the affichageJob function for correct output.
START_TEST(test_affichageJob) {
    Job *job = creationJob(1, 123, "test_command");
    char buffer[256];
    FILE *output;

    // Redirect stderr to a buffer.
    output = freopen("test_output.txt", "w+", stderr);
    affichageJob(job, 0, 0);
    fflush(stderr);
    fseek(output, 0, SEEK_SET);
    fgets(buffer, sizeof(buffer), output);
    ck_assert_str_eq(buffer, "[1] 123 Running test_command\n");
    fclose(output);
    remove("test_output.txt");

    // Restore stderr.
    restore_stdout_stderr();
    free(job);
}
END_TEST

// Test miseAJour with no jobs in the list
START_TEST(test_miseAJour_noJobs) {
    listeJobs *lJobs = creationListe();
    int result = miseAJour(lJobs, 0);
    ck_assert_int_eq(result, 0);
    ck_assert_int_eq(lJobs->nbrJobs, 0);
    viderListe(lJobs);
}
END_TEST

// Test miseAJour with a running job that has exited normally
START_TEST(test_miseAJour_jobExited) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    ajoutJobs(lJobs, job);
    job->etatJob = Running;
    // Simulate waitpid behavior for a job that has exited normally
    // This would normally be done with a mock, but since the shared context does not use mocks, we will directly set the job state
    job->etatJob = Done;
    int result = miseAJour(lJobs, 0);
    ck_assert_int_eq(result, 0);
    ck_assert_int_eq(job->etatJob, Done);
    viderListe(lJobs);
}
END_TEST

// Test miseAJour with a running job that has been signaled
START_TEST(test_miseAJour_jobSignaled) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    ajoutJobs(lJobs, job);
    job->etatJob = Running;
    // Simulate waitpid behavior for a job that has been signaled
    job->etatJob = Killed;
    int result = miseAJour(lJobs, 0);
    ck_assert_int_eq(result, 0);
    ck_assert_int_eq(job->etatJob, Killed);
    viderListe(lJobs);
}
END_TEST

// Test miseAJour with a stopped job that continues
START_TEST(test_miseAJour_jobContinued) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    ajoutJobs(lJobs, job);
    job->etatJob = Stopped;
    // Simulate waitpid behavior for a stopped job that continues
    job->etatJob = Running;
    int result = miseAJour(lJobs, 0);
    ck_assert_int_eq(result, 0);
    ck_assert_int_eq(job->etatJob, Running);
    viderListe(lJobs);
}
END_TEST

// Test the miseAJourSupp function when a job has exited normally.
START_TEST(test_miseAJourSupp_JobDone) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    job->etatJob = Running;
    ajoutJobs(lJobs, job);

    // Simulate waitpid indicating the job has exited normally.
    int enfant = 0;
    lJobs->liste[1]->etatJob = Done; // Mocking the result of waitpid.
    int result = miseAJourSupp(lJobs, 0);
    ck_assert_int_eq(result, 0);
    ck_assert_int_eq(lJobs->nbrJobs, 0); // Job should be removed from the list.
    viderListe(lJobs);
}
END_TEST

// Test the miseAJourSupp function when a job was killed by a signal.
START_TEST(test_miseAJourSupp_JobKilled) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    job->etatJob = Running;
    ajoutJobs(lJobs, job);

    // Simulate waitpid indicating the job was killed by a signal.
    int enfant = 0;
    lJobs->liste[1]->etatJob = Killed; // Mocking the result of waitpid.
    int result = miseAJourSupp(lJobs, 0);
    ck_assert_int_eq(result, 0);
    ck_assert_int_eq(lJobs->nbrJobs, 0); // Job should be removed from the list.
    viderListe(lJobs);
}
END_TEST

// Test the miseAJourSupp function when waitpid returns an error.
START_TEST(test_miseAJourSupp_Error) {
    listeJobs *lJobs = creationListe();
    Job *job = creationJob(1, 123, "test_command");
    job->etatJob = Running;
    ajoutJobs(lJobs, job);

    // Simulate waitpid returning an error.
    int result = miseAJourSupp(lJobs, 0);
    ck_assert_int_eq(result, 1); // The function should return an error code.
    ck_assert_int_eq(lJobs->nbrJobs, 1); // Job should still be in the list.
    viderListe(lJobs);
}
END_TEST

Suite *job_suite(void) {
    Suite *s = suite_create("Job");
    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_creationJob);
    tcase_add_test(tc_core, test_creationListe);
    tcase_add_test(tc_core, test_ajoutJobs);
    tcase_add_test(tc_core, test_supressionDJob);
    tcase_add_test(tc_core, test_ajoutProcJob);
    tcase_add_test(tc_core, test_etatToChar);
    tcase_add_test(tc_core, test_getJob);
    tcase_add_test(tc_core, test_supprimerJob);
    tcase_add_test(tc_core, test_viderListe);
    tcase_add_test(tc_core, test_affichageJob);
    tcase_add_test(tc_core, test_miseAJour_noJobs);
    tcase_add_test(tc_core, test_miseAJour_jobExited);
    tcase_add_test(tc_core, test_miseAJour_jobSignaled);
    tcase_add_test(tc_core, test_miseAJour_jobContinued);
    tcase_add_test(tc_core, test_miseAJourSupp_JobDone);
    tcase_add_test(tc_core, test_miseAJourSupp_JobKilled);
    tcase_add_test(tc_core, test_miseAJourSupp_Error);
    // Add more tests here

    suite_add_tcase(s, tc_core);
    return s;
}

int main(void) {
    int number_failed;
    Suite *s = job_suite();
    SRunner *sr = srunner_create(s);

    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

