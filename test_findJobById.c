#include <check.h>
#include "auxJobs.c" // Adjust the import as necessary.

START_TEST(test_findJobById_returns_correct_job) {
    listeJobs lJobs;
    Job job1 = {.id = 1};
    Job job2 = {.id = 2};
    lJobs.liste[0] = &job1;
    lJobs.liste[1] = &job2;
    lJobs.surveilleJob = 2;

    Job *foundJob = findJobById(&lJobs, 2);
    ck_assert_ptr_eq(foundJob, &job2);
}
END_TEST

START_TEST(test_findJobById_returns_NULL_for_nonexistent_id) {
    listeJobs lJobs;
    Job job1 = {.id = 1};
    lJobs.liste[0] = &job1;
    lJobs.surveilleJob = 1;

    Job *foundJob = findJobById(&lJobs, 999);
    ck_assert_ptr_eq(foundJob, NULL);
}
END_TEST

START_TEST(test_findJobById_returns_NULL_for_empty_list) {
    listeJobs lJobs;
    lJobs.surveilleJob = 0;

    Job *foundJob = findJobById(&lJobs, 1);
    ck_assert_ptr_eq(foundJob, NULL);
}
END_TEST

START_TEST(test_findJobById_handles_NULL_pointers_in_list) {
    listeJobs lJobs;
    Job job1 = {.id = 1};
    lJobs.liste[0] = NULL;
    lJobs.liste[1] = &job1;
    lJobs.surveilleJob = 2;

    Job *foundJob = findJobById(&lJobs, 1);
    ck_assert_ptr_eq(foundJob, &job1);
}
END_TEST

Suite *job_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("Job");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_findJobById_returns_correct_job);
    tcase_add_test(tc_core, test_findJobById_returns_NULL_for_nonexistent_id);
    tcase_add_test(tc_core, test_findJobById_returns_NULL_for_empty_list);
    tcase_add_test(tc_core, test_findJobById_handles_NULL_pointers_in_list);
    suite_add_tcase(s, tc_core);

    return s;
}

int main(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = job_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
