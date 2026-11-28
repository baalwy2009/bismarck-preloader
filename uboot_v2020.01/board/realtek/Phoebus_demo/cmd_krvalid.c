#include <common.h>
#include <command.h>
#include <env.h>
#include <u-boot/crc.h>

#define KRVALID_MISSING_ENV 99999

static int check_fw(int idx)
{
	char buf[256];
	char cmd[256];
	ulong kcrc = 0, rcrc = 0, addr, len, crc;
	int have_k = 0, have_r = 0;

	memset(buf, 0, sizeof(buf));

	if (env_get_ulong("krvalid_skip", 10, 0)) {
		printf("FW%d CRC OK. checking skipped.\n", idx);
		return 0;
	}

	snprintf(buf, sizeof(buf), "kr_kcrc%d", idx);
	if (env_get(buf)) {
		kcrc = env_get_ulong(buf, 16, 0);
		have_k = 1;
	}

	snprintf(buf, sizeof(buf), "kr_rcrc%d", idx);
	if (env_get(buf)) {
		rcrc = env_get_ulong(buf, 16, 0);
		have_r = 1;
	}

	addr = env_get_ulong("freeAddr", 16, 0);
	if (!addr || !have_k || !have_r) {
		printf("FW%d CRC OK. assume fw crc ok\n", idx);
		return 0;
	}

	snprintf(cmd, sizeof(cmd), "ubi part ubidev_fw%d", idx);
	if (run_command(cmd, 0)) {
		printf("FW%d CRC fail. Error read [%s]\n", idx, cmd);
		return -1;
	}

	snprintf(cmd, sizeof(cmd), "ubi read %08lx %s", addr, "ubi_k");
	if (run_command(cmd, 0)) {
		printf("FW%d CRC fail. Error read [%s]\n", idx, cmd);
		return -1;
	}

	len = env_get_ulong("ubi_len_read", 16, 0);
	if (!len) {
		printf("FW%d CRC fail. %s len = 0\n", idx, "ubi_k");
		return -2;
	}

	crc = crc32(0, (const unsigned char *)addr, len);
	if (crc != kcrc) {
		printf("FW%d CRC fail. Error %s checking failed (%08lx != %08lx)\n",
		       idx, "ubi_k", crc, kcrc);
		return -3;
	}

	snprintf(cmd, sizeof(cmd), "ubi read %08lx %s", addr, "ubi_r");
	if (run_command(cmd, 0)) {
		printf("FW%d CRC fail. Error read [%s]\n", idx, cmd);
		return -1;
	}

	len = env_get_ulong("ubi_len_read", 16, 0);
	if (!len) {
		printf("FW%d CRC fail. %s len = 0\n", idx, "ubi_r");
		return -2;
	}

	crc = crc32(0, (const unsigned char *)addr, len);
	if (crc != rcrc) {
		printf("FW%d CRC fail. Error %s checking failed (%08lx != %08lx)\n",
		       idx, "ubi_r", crc, rcrc);
		return -3;
	}

	printf("FW%d CRC OK\n", idx);
	return 0;
}

static int do_krvalid(cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[])
{
	ulong tryactive = env_get_ulong("sw_tryactive", 10, KRVALID_MISSING_ENV);
	const char *old;
	char buf[16];
	int active, other, trial, changed = 0;

	if (tryactive < 2) {
		active = (int)tryactive;
		trial = 1;
	} else {
		ulong commit = env_get_ulong("sw_commit", 10, KRVALID_MISSING_ENV);

		if (commit == KRVALID_MISSING_ENV) {
			printf("fw crc check skip, no sw_commit\n");
			return 0;
		}
		active = commit > 0;
		trial = 0;
	}

	if (check_fw(active) >= 0)
		return 0;

	other = 1 - active;
	if (check_fw(other) < 0) {
		printf("Error Both fw crc check failed\n");
		return 1;
	}

	if (trial) {
		env_set_ulong("sw_tryactive", 2);
		printf("adjust sw_tryactive %d->%d\n", active, 2);
		changed = 1;
	}

	snprintf(buf, sizeof(buf), "%d", other);

	old = env_get("sw_commit");
	if (!old) {
		printf("sw_commit empty, set %s\n", buf);
	} else if (strcmp(old, buf)) {
		printf("old sw_commit [%s] is different to new [%s], set new value\n",
		       old, buf);
	}

	if (!old || strcmp(old, buf)) {
		env_set("sw_commit", buf);
		changed = 1;
	}

	printf("adjust sw_commit to %s\n", buf);
	printf("\n***********************************\n");
	printf("BOOT FW SLOT is CHANGED to %s!!!\n", buf);
	printf("***********************************\n");

	if (changed)
		do_reset(NULL, 0, 0, NULL);

	return 0;
}

U_BOOT_CMD(
	krvalid, 1, 1, do_krvalid,
	"Validate kr image",
	"Description:\n"
	"Validate kr image and adjust sw_tryactive, sw_commit env variables if validation failed."
);
