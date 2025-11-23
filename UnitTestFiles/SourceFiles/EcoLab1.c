/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   EcoLab1
 * </сводка>
 *
 * <описание>
 *   Данный исходный файл является точкой входа
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */


/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoFileSystemManagement1.h"
#include "IdEcoLab1.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorD.h"
#include "IdEcoCalculatorE.h"
#include <time.h>

int ECOCDECLMETHOD comparator(const void* a, const void* b) {
    int32_t int_a = *((const int32_t*)a);
    int32_t int_b = *((const int32_t*)b);
    return (int_a > int_b) - (int_a < int_b);
}

/*
 *
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Функция EcoMain - точка входа
 * </описание>
 *
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    /* Указатель на системный интерфейс */
    IEcoSystem1* pISys = 0;
    /* Указатель на интерфейс работы с системной интерфейсной шиной */
    IEcoInterfaceBus1* pIBus = 0;
    /* Указатель на интерфейс работы с памятью */
    IEcoMemoryAllocator1* pIMem = 0;

    int32_t* combArray = 0;
    int32_t* qsortArray = 0;
    uint32_t n = 0;
    uint32_t i = 0;
    uint32_t k = 0;
    clock_t combBegin, combEnd, qsortBegin, qsortEnd;
    int32_t operation_result = 0;

    /* Указатель на тестируемый интерфейс */
    IEcoLab1* pIEcoLab1 = 0;
    IEcoCalculatorX* pICalculatorX = 0;
    IEcoCalculatorY* pICalculatorY = 0;

    /* Проверка и создание системного интрефейса */
    if (pISys == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void **)&pISys);
        if (result != 0 && pISys == 0) {
        /* Освобождение системного интерфейса в случае ошибки */
            goto Release;
        }
    }

    /* Получение интерфейса для работы с интерфейсной шиной */
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result != 0 || pIBus == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
#ifdef ECO_LIB
    /* Регистрация статического компонента для работы со списком */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_1F5DF16EE1BF43B999A434ED38FE8F3A);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
#endif
    /* Получение интерфейса управления памятью */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryAllocator1, (void**) &pIMem);

    /* Проверка */
    if (result != 0 || pIMem == 0) {
        /* Освобождение системного интерфейса в случае ошибки */
        goto Release;
    }

    /* Получение тестируемого интерфейса */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0, &IID_IEcoLab1, (void**) &pIEcoLab1);
    if (result != 0 || pIEcoLab1 == 0) {
        /* Освобождение интерфейсов в случае ошибки */
        goto Release;
    }

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorX, (void**)&pICalculatorX);
    if (result != 0 || pICalculatorX == 0) {
        goto Release;
    }

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorY, (void**)&pICalculatorY);
    if (result != 0 || pICalculatorY == 0) {
        goto Release;
    }

    k = 0;
    while (k <= 20) {
        n = (uint32_t)pow(2, k);

        combArray = (int32_t*)pIMem->pVTbl->Alloc(pIMem, n * sizeof(int32_t));
        qsortArray = (int32_t*)pIMem->pVTbl->Alloc(pIMem, n * sizeof(int32_t));
        for (i = 0; i < n; i++) {
            int32_t randomValue = rand();
            combArray[i] = randomValue;
            qsortArray[i] = randomValue;
        }

        combBegin = clock();
        pIEcoLab1->pVTbl->CombSort(pIEcoLab1, combArray, n, sizeof(int32_t), comparator);
        combEnd = clock();

        qsortBegin = clock();
        qsort(qsortArray, n, sizeof(int32_t), comparator);
        qsortEnd = clock();

        printf("n=%u; comb_time=%u; qsort_time=%u\n", n, combEnd - combBegin, qsortEnd - qsortBegin);

        /* Освобождение памяти */
        pIMem->pVTbl->Free(pIMem, combArray);
        pIMem->pVTbl->Free(pIMem, qsortArray);
        combArray = 0;
        qsortArray = 0;

        k++;
    }

    printf("Operations test:\n");
    operation_result = pICalculatorX->pVTbl->Addition(pICalculatorX, 10, 5);
    if (operation_result == 15) {
        printf("    IEcoCalculatorX: 10 + 5 = %d: Success\n", operation_result);
    } else {
        printf("    IEcoCalculatorX: 10 + 5 = %d: Wrong\n", operation_result);
    }

    operation_result = pICalculatorX->pVTbl->Subtraction(pICalculatorX, 10, 5);
    if (operation_result == 5) {
        printf("    IEcoCalculatorX: 10 - 5 = %d: Success\n", operation_result);
    } else {
        printf("    IEcoCalculatorX: 10 - 5 = %d: Wrong\n", operation_result);
    }

    operation_result = pICalculatorY->pVTbl->Multiplication(pICalculatorY, 10, 5);
    if (operation_result == 50) {
        printf("    IEcoCalculatorY: 10 * 5 = %d: Success\n", operation_result);
    } else {
        printf("    IEcoCalculatorY: 10 * 5 = %d: Wrong\n", operation_result);
    }

    operation_result = pICalculatorY->pVTbl->Division(pICalculatorY, 10, 5);
    if (operation_result == 2) {
        printf("    IEcoCalculatorY: 10 / 5 = %d: Success\n", operation_result);
    } else {
        printf("    IEcoCalculatorY: 10 / 5 = %d: Wrong\n", operation_result);
    }

    pICalculatorX->pVTbl->Release(pICalculatorX);
    pICalculatorY->pVTbl->Release(pICalculatorY);

    printf("Test interface accessibility:\n");
    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorX, (void**)&pICalculatorX);
    if (result == 0) {
        pICalculatorX->pVTbl->Release(pICalculatorX);
        printf("    IEcoLab1 -> IEcoCalculatorX: Success\n");
    } else {
        printf("    IEcoLab1 -> IEcoCalculatorX: Error %d\n", result);
    }

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorY, (void**)&pICalculatorY);
    if (result == 0) {
        pICalculatorY->pVTbl->Release(pICalculatorY);
        printf("    IEcoLab1 -> IEcoCalculatorY: Success\n");
    } else {
        printf("    IEcoLab1 -> IEcoCalculatorY: Error %d\n", result);
    }

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoLab1, (void**)&pIEcoLab1);
    if (result == 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
        printf("    IEcoLab1 -> IEcoLab1: Success\n");
    } else {
        printf("    IEcoLab1 -> IEcoLab1: Error %d\n", result);
    }

    result = pICalculatorX->pVTbl->QueryInterface(pICalculatorX, &IID_IEcoCalculatorY, (void**)&pICalculatorY);
    if (result == 0) {
        pICalculatorY->pVTbl->Release(pICalculatorY);
        printf("    IEcoCalculatorX -> IEcoCalculatorY: Success\n");
    } else {
        printf("    IEcoCalculatorX -> IEcoCalculatorY: Error %d\n", result);
    }

    result = pICalculatorX->pVTbl->QueryInterface(pICalculatorX, &IID_IEcoLab1, (void**)&pIEcoLab1);
    if (result == 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
        printf("    IEcoCalculatorX -> IEcoLab1: Success\n");
    } else {
        printf("    IEcoCalculatorX -> IEcoLab1: Error %d\n", result);
    }

    result = pICalculatorX->pVTbl->QueryInterface(pICalculatorX, &IID_IEcoCalculatorX, (void**)&pICalculatorX);
    if (result == 0) {
        pICalculatorX->pVTbl->Release(pICalculatorX);
        printf("    IEcoCalculatorX -> IEcoCalculatorX: Success\n");
    } else {
        printf("    IEcoCalculatorX -> IEcoCalculatorX: Error %d\n", result);
    }

    result = pICalculatorY->pVTbl->QueryInterface(pICalculatorY, &IID_IEcoCalculatorX, (void**)&pICalculatorX);
    if (result == 0) {
        pICalculatorX->pVTbl->Release(pICalculatorX);
        printf("    IEcoCalculatorY -> IEcoCalculatorX: Success\n");
    } else {
        printf("    IEcoCalculatorY -> IEcoCalculatorX: Error %d\n", result);
    }

    result = pICalculatorY->pVTbl->QueryInterface(pICalculatorY, &IID_IEcoCalculatorY, (void**)&pICalculatorY);
    if (result == 0) {
        pICalculatorY->pVTbl->Release(pICalculatorY);
        printf("    IEcoCalculatorY -> IEcoCalculatorY: Success\n");
    } else {
        printf("    IEcoCalculatorY -> IEcoCalculatorY: Error %d\n", result);
    }

    result = pICalculatorY->pVTbl->QueryInterface(pICalculatorY, &IID_IEcoLab1, (void**)&pIEcoLab1);
    if (result == 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
        printf("    IEcoCalculatorY -> IEcoLab1: Success\n");
    } else {
        printf("    IEcoCalculatorY -> IEcoLab1: Error %d\n", result);
    }
    system("Pause");

Release:

    /* Освобождение интерфейса для работы с интерфейсной шиной */
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }

    /* Освобождение интерфейса работы с памятью */
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }

    /* Освобождение тестируемого интерфейса */
    if (pIEcoLab1 != 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
    }


    /* Освобождение системного интерфейса */
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }

    return result;
}

