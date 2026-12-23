#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_err.h"
static const char *TAG = "TASK6";
static void wifi_event_handler(void *arg, 
    esp_event_base_t event_base, 
    int32_t event_id,
    void *event_data)
    {
        if(event_base == WIFI_EVENT)
        {
            if(event_id == WIFI_EVENT_STA_START)
            {
                ESP_LOGI(TAG, "Wi-Fi started. Connecting...");
                esp_wifi_connect();
            }
            else if(event_id == WIFI_EVENT_STA_DISCONNECTED)
            {
                ESP_LOGI(TAG, "Wi-Fi disconnected. Reconnecting...");
                esp_wifi_connect();
            }
        }
        else if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
        {
            ESP_LOGI(TAG, "Wi-Fi connected successfully!");
        }
    }
void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t wifi_config = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&wifi_config));
    ESP_ERROR_CHECK(esp_event_handler_register(
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL
    ));
    ESP_ERROR_CHECK(esp_event_handler_register(
        IP_EVENT,
        IP_EVENT_STA_GOT_IP,
        &wifi_event_handler,
        NULL
    ));
    wifi_config_t sta_config = {
        .sta ={
            .ssid = "Kingfisher"
            .password = "9neuzpnh1f6iupdh4cc9bc"
        }
    }
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &sta_config));
    ESP_ERROR_CHECK(esp_wifi_start());
}